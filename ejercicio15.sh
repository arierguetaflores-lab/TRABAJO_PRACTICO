#!/bin/bash

UMBRAL=85
LOG="alerta_ram.log"
CRITICOS="systemd|init|kthreadd|sshd|Xorg|gnome-shell|dbus-daemon|NetworkManager|login|bash|gdm"

while true; do
    uso=$(free | awk '/^Mem:/ {printf "%d", (2-7)/$2*100}')

    echo "Uso actual de RAM: ${uso}%"

    if [ "$uso" -gt "$UMBRAL" ]; then
        linea=$(ps -eo pid,comm,%mem --sort=-%mem --no-headers |
        awk -v crit="^($CRITICOS)$" '$1>2 && $2 !~ crit {print; exit}')

        pid=$(echo "$linea" | awk '{print $1}')
        nombre=$(echo "$linea" | awk '{print $2}')
        mem=$(echo "$linea" | awk '{print $3}')

        if [ -n "$pid" ]; then
            echo "$(date '+%Y-%m-%d %H:%M:%S') | Proceso: $nombre | PID: $pid" >> "$LOG"

            echo "ALERTA: RAM al ${uso}%"
            echo "Proceso: $nombre"
            echo "PID: $pid"
            echo "Memoria del proceso: ${mem}%"

            if read -t 5 -p "Desea finalizar el proceso? (s/n): " resp; then
                if [ "$resp" = "s" ] || [ "$resp" = "S" ]; then
                    actual=$(ps -p "$pid" -o comm=)


                    if [ "$actual" = "$nombre" ]; then
                        echo "Proceso identificado. No se ejecuta kill -9 durante esta prueba."
                    else
                        echo "El proceso ya no existe o cambio."
                    fi
                else
                    echo "No se finalizo el proceso."
                fi
            else
                echo
                echo "Tiempo agotado. No se finalizo el proceso."
            fi
        fi
    fi

    sleep 3
done
