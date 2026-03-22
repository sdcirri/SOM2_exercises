#!/bin/bash

read -p "Inserisci il path di una directory: " dirpath

if ! [ -d "$dirpath" ]; then
	echo "Path di directory $dirpath non valido" >&2
	exit 1
else
	echo -n "Numero di files contenuti (incluse subdirectories): "
	ls -1 "$dirpath" | wc --lines
	echo -n "File più grande: "
	ls -1Sp "$dirpath" | grep -v "/" | head -n1
	echo -n "File modificato più di recente: "
	ls -1tp "$dirpath" | grep -v "/" | head -n1
	exit 0
fi

