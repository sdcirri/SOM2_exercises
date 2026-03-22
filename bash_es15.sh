#!/bin/bash

if [ $# -ne 2 ]; then
	echo "Parametri non validi!" >&2
	exit 1
elif [ $1 -ge 100 ] || [ $2 -ge 100 ]; then
	echo "Parametri troppo grandi!" >&2
	exit 2
elif [ $1 -gt $2 ]; then
	echo "Primo parametro troppo grande" >&2
	exit 22
elif [ $(($2 - $1)) -le 10 ]; then
	echo "La differenza tra i due parametri è $(($2 - $1)) <= 10" >&2
	exit 11
else
	for i in $(seq $1 $2); do
		if [ $(($i % 3)) -eq 0 ] && [ $(($i % 5)) -ne 0 ]; then
			echo "$i"
		fi
	done
	exit 0
fi

