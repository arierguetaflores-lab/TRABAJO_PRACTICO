#!/bin/bash

if [ $# -ne 1 ]; then
    echo "Uso: $0 <direccion_IP>"
    exit 1
fi

ip="$1"

ttl=$(ping -c 1 -W 2 "$ip" 2>/dev/null | grep -io 'ttl=[0-9]*' | cut -d= -f2)

if [ -z "$ttl" ]; then
    echo "No hubo respuesta de $ip"
    exit 1
fi

if [ "$ttl" -le 64 ]; then
    so="Linux / Unix"
elif [ "$ttl" -le 128 ]; then
    so="Windows"
else
    so="Cisco / Solaris / equipo de red"
fi

echo "IP: $ip"
echo "TTL recibido: $ttl"
echo "Sistema operativo probable: $so"
