#!/bin/bash

function homesize() {
	# Parametri: $1 utente da analizzare
	# Ritorna: la dimensione della home dell'utente
	# NOTA! Bisogna avere l'accesso in lettura alla home e a TUTTE le
	# sottodirectory per avere risultati accurati
	local home=$(grep -E "^$1" < /etc/passwd | cut -d":" -f6)
	echo "Analizzando la home di $1 ($home)..."
	return $(du -s "$home" | cut -f1)
}

if [ $UID -ne 0 ]; then
	echo -e "Attenzione! Esecuzione come utente non privilegiato,\ni risultati possono essere inesatti!" >&2
fi

# Lista di utenti
users=( $(cut -d\: -f1 /etc/passwd) )

# Lista degli utenti+dimensione home
declare -A usersfiles
for i in "${users[@]}"; do
	homesize "$i"
	usersfiles["$i"]="$?"
done

# Genera un csv della lista e lo ordina con sort
for k in "${!usersfiles[@]}"; do
	echo "${usersfiles[$k]},$k"
done | sort -rn | head -n5 | cut -d"," -f2	# La dimensione non ci interessa

