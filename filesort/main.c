#include <sys/stat.h>
#include <sys/wait.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <stdio.h>

/**
 * Programma che visita ricorsivamente la directory
 * passata come parametro e copia tutti gli eseguibili
 * nella directory exec e tutti i file regolari nella
 * directory regular
 */

int cp(char *src, char *dst) {
	FILE *srcp = fopen(src, "r"), *dstp = fopen(dst, "w+");
	if(srcp == NULL) return -1;
	if(dstp == NULL) {
		fclose(srcp);
		return -1;
	}
	struct stat test;
	stat(src, &test);

	size_t size = test.st_size;
	char *buf = malloc(size + 1);
	fread(buf, size, 1, srcp);
	fclose(srcp);

	fwrite(buf, size, 1, dstp);
	fclose(dstp);

	free(buf);
	return 0;
}

int visit(char *rootd, size_t maxdepth, size_t depth, size_t nproc) {
	if(maxdepth && depth >= maxdepth) return 0;

	char **subdirbuf = malloc(sizeof(char*));
	size_t di = 0, sroot = strlen(rootd);
	struct dirent *direntry;
	DIR *d = opendir(rootd);

	while((direntry = readdir(d)) != NULL) {
		if(strcmp(direntry->d_name, ".") == 0 || strcmp(direntry->d_name, "..") == 0) continue;
		switch(direntry->d_type) {
			case DT_DIR:
				size_t s = strlen(direntry->d_name);
				subdirbuf[di] = malloc(s + sroot + 2);
				memset(subdirbuf[di], 0, s + sroot + 2);
				strncpy(subdirbuf[di], rootd, sroot);
				strncat(subdirbuf[di], "/", 2);
				strncat(subdirbuf[di], direntry->d_name, s);
				++di;
				subdirbuf = realloc(subdirbuf, (di + 1) * sizeof(char*));
				break;

			case DT_REG:
				struct stat fs;
				stat(direntry->d_name, &fs);
				size_t sbase = strlen(direntry->d_name);
				char *dst, *src = malloc(sroot + sbase + 2);
				memset(src, 0, sroot + sbase + 2);
				strncpy(src, rootd, sroot);
				strncat(src, "/", 2);
				strncat(src, direntry->d_name, sbase);

				if(fs.st_mode & S_IXUSR) {		// Eseguibile
					dst = malloc(sbase + 6);
					memset(dst, 0, sbase + 6);
					strncpy(dst, "exec/", 5);
				}
				else {
					dst = malloc(sbase + 9);
					memset(dst, 0, sbase + 9);
					strncpy(dst, "regular/", 8);
				}

				strncat(dst, direntry->d_name, sbase);
				if(cp(src, dst) == -1) {
					free(subdirbuf);
					perror("Errore nella copia di un file");
					fprintf(stderr, "src = %s\ndst = %s\n", src, dst);
					free(src);
					free(dst);
					return 1;
				}
				struct stat oldstat;
				stat(dst, &oldstat);
				mode_t oldmode = oldstat.st_mode;
				chmod(dst, oldmode & 0766);
				printf("%s -> %s\n", src, dst);
				free(src);
				free(dst);
				break;
		}
	}

	closedir(d);

	size_t due = di + 1, running = 0, subnproc = (nproc - due) / due;
	int *pids = malloc((di + 1) * sizeof(int)), *statuses = malloc((di + 1) * sizeof(int));

	for(size_t j = 0; j < di; j++) {
		if(running < nproc) {
			pids[j] = fork();
			switch(pids[j]) {
				case -1:
					perror("Errore in fork()");
					exit(2);
				case 0:
					_exit(visit(subdirbuf[j], maxdepth, depth + 1, subnproc));
				default:
					++running;
			}
		}
		else {
			waitpid(pids[j - 1], &(statuses[j - 1]), 0);
			if(statuses[j - 1] != 0) {
				for(size_t k = 0; k < di; k++)
					free(subdirbuf[k]);
				free(subdirbuf);
				return statuses[j - 1];
			}
			else --running, --j;
		}
	}

	size_t ret = 0;
	for(size_t j = 0; j < di; j++) {
		waitpid(pids[j], &(statuses[j]), 0);
		if(statuses[j] != 0) ret = statuses[j];
		free(subdirbuf[j]);
	}
	free(subdirbuf);
	free(pids);
	free(statuses);
	return 0;
}

int main(int argc, char **argv) {
	if(argc < 4) {
		fprintf(stderr, "USAGE: %s <dir> <maxdepth> <nproc>\n", argv[0]);
		return 1;
	}

	struct stat st;

	if(stat(argv[1], &st) == -1) {
		fprintf(stderr, "Impossibile accedere alla directory richiesta\n");
		return 2;
	}

	size_t maxdepth = atoi(argv[2]), nproc = atoi(argv[3]);
	if(nproc == 0) {
		fprintf(stderr, "Errore nel parsing dell'argomento: nproc (%s)\n", argv[3]);
		return 1;
	}
	if(stat("exec", &st) == -1) mkdir("exec", 0700);
	if(stat("regular", &st) == -1) mkdir("regular", 0700);

	return visit(argv[1], maxdepth, 0, nproc);
}

