# Ошибка датчика не должна препятствовать обычной загрузке D5.
for m in mc videodev v4l2-async v4l2-fwnode videobuf2-common videobuf2-memops videobuf2-v4l2 videobuf2-dma-sg ov8856 i2c-qcom-cci qcom-camss; do
    if ! $bb insmod "/$m.ko"; then
        log "CAMERA failed=$m"
        break
    fi
done
if [ -d /sys/bus/i2c/drivers/ov8856 ]; then
    log "CAMERA ov8856 registered"
fi
