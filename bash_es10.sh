#!/bin/bash

if [ $# -gt 1 ]; then
	echo "Errore: troppi parametri" >&2
	exit 1
elif [ $# -lt 1 ]; then
	echo "Errore: nessun parametro fornito" >&2
	exit 1
else
	$1
	status=$?
	if [ $status -ne 0 ]; then
		echo "Errore: $status" > err.txt
	fi
	exit 0
fi

