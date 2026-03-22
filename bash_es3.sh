#!/bin/bash

if [[ $# < 3 ]]; then
	echo "Parametri non validi!" >&2
	exit 1
elif [ "$1" = "+" ]; then
	echo "Valore calcolato [somma] => $(($2 + $3))"
elif [ "$1" = "*" ]; then
	echo "Valore calcolato [prodotto] => $(($2 * $3))"
else
	echo "Operatore non valido!" >&2
	exit 1
fi
exit 0

