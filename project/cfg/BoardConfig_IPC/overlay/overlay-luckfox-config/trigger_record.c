#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/select.h>
#include <errno.h>

#define GPIO_PATH "/sys/class/gpio"
#define TRIGGER_GPIO "33"

#define RECORD_DURATION_SEC 30

int gpio_export(int gpio) {
    char path[128];
    int fd;
    
    snprintf(path, sizeof(path), "%s/export", GPIO_PATH);
    fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("Failed to open export");
        return -1;
    }
    char gpio_str[16];
    snprintf(gpio_str, sizeof(gpio_str), "%d", gpio);
    write(fd, gpio_str, strlen(gpio_str));
    close(fd);
    return 0;
}

int gpio_set_direction(int gpio, int input) {
    char path[128];
    int fd;
    
    snprintf(path, sizeof(path), "%s/gpio%d/direction", GPIO_PATH, gpio);
    fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("Failed to open direction");
        return -1;
    }
    if (input)
        write(fd, "in", 2);
    else
        write(fd, "out", 3);
    close(fd);
    return 0;
}

int gpio_wait_for_interrupt(int gpio, int timeout_sec) {
    char path[128];
    char value;
    int fd;
    fd_set rfds;
    struct timeval tv;
    
    snprintf(path, sizeof(path), "%s/gpio%d/value", GPIO_PATH, gpio);
    fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open value");
        return -1;
    }
    
    while (1) {
        FD_ZERO(&rfds);
        FD_SET(fd, &rfds);
        tv.tv_sec = timeout_sec;
        tv.tv_usec = 0;
        
        int ret = select(fd + 1, &rfds, NULL, NULL, &tv);
        if (ret < 0) {
            perror("select");
            close(fd);
            return -1;
        } else if (ret == 0) {
            close(fd);
            return 0;
        } else {
            lseek(fd, 0, SEEK_SET);
            read(fd, &value, 1);
            if (value == '0') {
                usleep(50000);
                lseek(fd, 0, SEEK_SET);
                read(fd, &value, 1);
                if (value == '0') {
                    close(fd);
                    return 1;
                }
            }
        }
    }
}

void *trigger_record_thread(void *arg) {
    printf("[GPIO Trigger] Starting 30s recording...\n");
    system("echo '{\"method\":\"record_start\",\"params\":{\"channel\":0}}' > /tmp/rkipc.ini");
    sleep(RECORD_DURATION_SEC);
    printf("[GPIO Trigger] Stopping recording...\n");
    system("echo '{\"method\":\"record_stop\",\"params\":{\"channel\":0}}' > /tmp/rkipc.ini");
    return NULL;
}

int main(int argc, char *argv[]) {
    int gpio = 33;
    pthread_t tid;
    int recording = 0;
    int last_gpio_value = -1;
    
    printf("GPIO Trigger Recording Service Starting...\n");
    printf("Listening on GPIO1_A1 (GPIO%d)\n", gpio);
    
    if (gpio_export(gpio) < 0) {
        fprintf(stderr, "Failed to export GPIO\n");
        return -1;
    }
    
    if (gpio_set_direction(gpio, 1) < 0) {
        fprintf(stderr, "Failed to set GPIO direction\n");
        return -1;
    }
    
    printf("Waiting for GPIO trigger (falling edge)...\n");
    
    while (1) {
        int result = gpio_wait_for_interrupt(gpio, 5);
        
        if (result < 0) {
            usleep(100000);
            continue;
        }
        
        char path[128];
        int fd;
        char value;
        
        snprintf(path, sizeof(path), "%s/gpio%d/value", GPIO_PATH, gpio);
        fd = open(path, O_RDONLY);
        if (fd >= 0) {
            read(fd, &value, 1);
            close(fd);
            
            int current_value = (value == '0') ? 0 : 1;
            
            if (last_gpio_value != current_value && current_value == 0) {
                if (!recording) {
                    printf("[GPIO Trigger] Trigger detected! Starting recording...\n");
                    recording = 1;
                    pthread_create(&tid, NULL, trigger_record_thread, NULL);
                    pthread_detach(tid);
                } else {
                    printf("[GPIO Trigger] Already recording, ignored trigger\n");
                }
            }
            
            last_gpio_value = current_value;
        }
        
        sleep(0.1);
    }
    
    return 0;
}