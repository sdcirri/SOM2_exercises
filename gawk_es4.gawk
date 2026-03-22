BEGIN {
	totClienti = 0;
	totSpesa = 0;
	totNaz = 0;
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
}
