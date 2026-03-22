BEGIN {
	totClienti = 0;
	totSpesa = 0;
	totNaz = 0;
	primoUltimo = 0;
	lenPU = 0;
}

tolower($1) ~ /^primo/ {
	primoUltimo = 1;
}

!/^#/ {
	split($5, pesoNaz, ",");
	thisNaz = pesoNaz[2];
	totClienti++;
	totSpesa += $3 * $2;
	if(naz[thisNaz])
		naz[thisNaz] += $2;
	else {
		naz[thisNaz] = $2;
		totNaz += 1;
	}
	if(primoUltimo)
		clientiPU[lenPU++] = $0;
}

tolower($1) ~ /^ultimo/ {
	primoUltimo = 0;
}

END {
	bestNazV = 0;
	for(i in naz) {
		if(naz[i] >= bestNazV) {
			bestNaz = i;
			bestNazV = naz[i];
		}
	}
	print "Clienti: "totClienti;
	print "Totale speso: "totSpesa;
	print "Nazionalità: "totNaz;
	print "Best: "bestNaz;
	print "Clienti da \"primo\" a \"ultimo\":";
	for(i in clientiPU)
		print clientiPU[i];
}
