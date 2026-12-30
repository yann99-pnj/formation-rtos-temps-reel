#!/bin/bash
# Compile et lance un programme du cours sur Linux ou WSL.
# Avant : git clone --depth 1 https://github.com/FreeRTOS/FreeRTOS-Kernel.git
# Usage : bash compiler.sh 01_taches.c
K=${KERNEL:-FreeRTOS-Kernel}; P=$K/portable/ThirdParty/GCC/Posix
gcc -O1 -w -I. -I$K/include -I$P -I$P/utils "$1" $K/{tasks,queue,list,timers}.c \
    $K/portable/MemMang/heap_4.c $P/port.c $P/utils/wait_for_event.c -lpthread -o /tmp/prog_rtos && /tmp/prog_rtos
