#!/bin/bash

VERDE="\e[32m"
ROJO="\e[31m"
RESET="\e[0m"

if [ $# -ne 2 ] || { [ "$1" != "bitcoin" ] && [ "$1" != "ethereum" ]; }; then
    echo "Uso: $0 <bitcoin|ethereum> <cantidad>"
    exit 1
fi

moneda="$1"
cantidad="$2"
anterior=""

if ! [[ "$cantidad" =~ ^[0-9]+([.][0-9]+)?$ ]] || [ "$(echo "$cantidad > 0" | bc)" -ne 1 ]; then
    echo "La cantidad debe ser un numero positivo."
    exit 1
fi

while true; do
    respuesta=$(curl -fsS --max-time 8 "https://api.coingecko.com/api/v3/simple/price?ids=${moneda}&vs_currencies=usd" 2>/dev/null)

    precio=$(echo "$respuesta" | grep -o '"usd":[0-9.]*' | cut -d: -f2)

    if ! [[ "$precio" =~ ^[0-9]+([.][0-9]+)?$ ]]; then
        echo "No se pudo obtener el precio. Reintentando en 30 segundos..."
        sleep 30
        continue
    fi

    valor=$(echo "scale=2; $precio * $cantidad" | bc)
    hora=$(date +%H:%M:%S)

    linea="[$hora] $moneda = \$$precio USD | $cantidad $moneda = \$$valor USD"

    if [ -z "$anterior" ]; then
        echo "$linea"
    elif [ "$(echo "$precio > $anterior" | bc)" -eq 1 ]; then
        echo -e "${VERDE}${linea} (SUBE)${RESET}"
    elif [ "$(echo "$precio < $anterior" | bc)" -eq 1 ]; then
        echo -e "${ROJO}${linea} (BAJA)${RESET}"
    else
        echo "$linea (SIN CAMBIOS)"
    fi

    anterior="$precio"


    sleep 10
done
