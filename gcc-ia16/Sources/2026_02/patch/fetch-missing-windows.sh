#!/bin/sh

set -e

mkdir -p missing-windows/include/sys
wget "https://ftp.netbsd.org/pub/NetBSD/NetBSD-current/src/include/ar.h" -O missing-windows/include/ar.h
wget "https://ftp.netbsd.org/pub/NetBSD/NetBSD-current/src/sys/sys/queue.h" -O missing-windows/include/sys/queue.h

