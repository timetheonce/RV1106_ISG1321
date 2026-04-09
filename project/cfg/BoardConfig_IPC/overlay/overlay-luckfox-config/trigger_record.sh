#!/bin/sh

TRIGGER_GPIO=33
RECORD_DURATION=30

echo "GPIO Trigger Recording Service Starting..."
echo "Listening on GPIO1_A1 (GPIO$TRIGGER_GPIO)"

if [ ! -d /sys/class/gpio/gpio$TRIGGER_GPIO ]; then
    echo $TRIGGER_GPIO > /sys/class/gpio/export
fi

echo "in" > /sys/class/gpio/gpio$TRIGGER_GPIO/direction

echo "Waiting for GPIO trigger (falling edge)..."

last_value=-1

while true; do
    value=$(cat /sys/class/gpio/gpio$TRIGGER_GPIO/value)
    
    if [ "$last_value" != "$value" ] && [ "$value" = "0" ]; then
        echo "[$(date)] Trigger detected! Starting $RECORD_DURATION second recording..."
        
        echo '{"method":"record_start","params":{"channel":0}}' > /tmp/rkipc.ini
        
        sleep $RECORD_DURATION
        
        echo "[$(date)] Stopping recording..."
        echo '{"method":"record_stop","params":{"channel":0}}' > /tmp/rkipc.ini
    fi
    
    last_value=$value
    sleep 0.1
done