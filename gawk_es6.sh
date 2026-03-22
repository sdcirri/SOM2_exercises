#!/bin/bash

# Assumendo $1 file di input e $2 file di output
if ! [ -f "$1" ]; then
	echo "File di input non valido!"
	exit 1
fi

declare -A naz=()
totClienti=0
totSpesa=0
totNaz=0

# Itera sulle linee di $1
for l in $(cat $1); do
	if ! grep -E "^#" <<< "$l"; then
		# Crea un array da l con separatore :
		IFS=":" read -ra sline <<< "$l"
		# Estrae la nazionalità
		thisnaz=$(cut -f2 -d"," <<< "${sline[4]}")
		totClienti=$(($totClienti + 1))
		totSpesa=$(($totSpesa + $((${sline[2]} * ${sline[1]}))))
		if [[ "${naz[$thisnaz]}" ]]; then
			naz["$thisnaz"]=$((${naz[$thisnaz]} + ${sline[1]}))
		else
			naz["$thisnaz"]=${sline[1]}
			totNaz=$(($totNaz + 1))
		fi
	fi
done

# Trova la miglior nazionalità
bestNazV=0
# Itera sulle chiavi di naz
for i in ${!naz[@]}; do
	if [ ${naz[$i]} -ge $bestNazV ]; then
		bestNaz=$i
		bestNazV=${naz[$i]}
	fi
done

echo "Clienti: $totClienti"
echo "Totale speso: $totSpesa"
echo "Nazionalià: $totNaz"
echo "Best: $bestNaz"

exit 0

