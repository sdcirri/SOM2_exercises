#!/bin/bash

# Contatori di multe per ogni targa
declare -A multe

if ! [ -f lista_multe.txt ]; then
	echo "File lista_multe.txt non trovato!" >&2
	exit 1
fi

for m in $(grep -vE "^\/\/\/" < lista_multe.txt | cut -d":" -f1); do
	if [ -z "${multe[$m]}" ]; then
		multe[$m]=1
	else
		multe[$m]=$((${multe[$m]} + 1))
	fi
done

for k in ${!multe[@]}; do
	echo "${k}___${multe[$k]}"
done

exit 0

