#!/bin/bash

for i in $(seq $#); do
	echo "$i"="${!i}"
done
