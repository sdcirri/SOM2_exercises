#!/bin/bash

function dirfiles() {
	# Parametri: $1 utente da analizzare
	# Ritorna: il numero di file regolari nella home dell'utente
	#  (escluse sotto-directories)
	local home=$(grep -E "^$1" < /etc/passwd | cut -d":" -f6)
	return $(find "$home" -maxdepth 1 -type f | wc --lines)
}

if [ $UID -ne 0 ]; then
	echo -e "Attenzione! Esecuzione come utente non privilegiato,\ni risultati possono essere inesatti!" >&2
fi

# Lista di utenti
users=( $(cut -d\: -f1 /etc/passwd) )

# Lista degli utenti+numero di files
declare -A usersfiles
for i in "${users[@]}"; do
	dirfiles "$i"
	usersfiles["$i"]="$?"
done

# Genera un csv della lista e lo ordina con sort
for k in "${!usersfiles[@]}"; do
	echo "${usersfiles[$k]},$k"
done | sort -rn | head -n5 | cut -d"," -f2	# Il numero di files non ci interessa

