#!/bin/bash

if [ $# -lt 1 ]; then
	echo "Errore: nessun file fornito!" >&2
	exit 1
elif ! [ -f "$1" ]; then
	echo "Errore: $1: file non trovato!" >&2
	exit 2
else
	while read i; do
		if [ -f "$i" ]; then
			du -s "$i"
		else
			echo "$i: non è un file" >&2
		fi
	done < "$1"
	exit 0
fi

