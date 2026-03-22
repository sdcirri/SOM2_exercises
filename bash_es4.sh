#!/bin/bash

function somma {
	return $(($1 + $2))
}

function prodotto {
	return $(($1 * $2))
}

if [[ $# < 3 ]]; then
	echo "Parametri non validi!" >&2
	exit 1
elif [ "$1" = "+" ]; then
	somma $2 $3
	echo "Valore calcolato [somma] => $?"
elif [ "$1" = "*" ]; then
	prodotto $2 $3
	echo "Valore calcolato [prodotto] => $?"
else
	echo "Operatore non valido!" >&2
	exit 1
fi
exit 0

