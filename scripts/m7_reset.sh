#!/bin/ash

echo stop > /sys/class/remoteproc/remoteproc0/state
echo -n /usr/lib/firmware > /sys/module/firmware_class/parameters/path
echo -n zero-m7.elf > /sys/class/remoteproc/remoteproc0/firmware
echo start > /sys/class/remoteproc/remoteproc0/state