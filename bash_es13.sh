#!/bin/bash

# Contatori di multe per ogni targa
declare -A multe

# Lista di multe massime e minime
declare -A maxmulte
declare -A maxmulteV
declare -A minmulte
declare -A minmulteV

if ! [ -f lista_multe.txt ]; then
	echo "File lista_multe.txt non trovato!" >&2
	exit 1
fi

OLDIFS="$IFS"
IFS=$'\n'
for m in $(grep -vE "^///" < lista_multe.txt); do
	targa=$(echo "$m" | cut -d":" -f1)
	imp=$(echo "$m" | cut -d":" -f5)
	if [ -z "${multe[$targa]}" ]; then
		multe[$targa]=1
	else
		multe[$targa]=$((${multe[$targa]} + 1))
	fi
	if [ -z "${maxmulteV[$targa]}" ] || [ $imp -gt ${maxmulteV[$targa]} ]; then
		maxmulteV[$targa]=$imp
		maxmulte[$targa]="$m"
	fi
	if [ -z "${minmulteV[$targa]}" ] || [ $imp -lt ${minmulteV[$targa]} ]; then
		minmulteV[$targa]=$imp
		minmulte[$targa]="$m"
	fi
done
IFS="$OLDIFS"

for k in ${!multe[@]}; do
	echo "${k}___${multe[$k]}"
	echo -e "\tImporto più elevato: ${maxmulte[$k]}"
	echo -e "\tImporto meno elevato: ${minmulte[$k]}"
done
exit 0

