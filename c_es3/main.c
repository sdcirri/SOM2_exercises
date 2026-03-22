#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <stdio.h>

static void int_handler(int fd) {
	close(fd);
	_exit(1);
}

int main() {
	sigset_t set;
	sigfillset(&set);
	sigdelset(&set, SIGUSR1);

	struct sigaction exit_on_sigusr1;
	exit_on_sigusr1.sa_flags = 0;
	exit_on_sigusr1.sa_mask = set;

	int mypipe[2], pid;
	pipe(mypipe);
	switch((pid = fork())) {
		case -1:
			perror("Impossibile eseguire fork");
			return 1;
		case 0:
			close(mypipe[1]);
			void c_handler() { int_handler(mypipe[0]); }
			exit_on_sigusr1.sa_handler = &c_handler;

			char obuf, *data = malloc(1);
			size_t n = 1;
			data[0] = 0;
			while(1) {
				sigprocmask(SIG_BLOCK, &set, NULL);		// Inizio sezione critica
				int status = read(mypipe[0], &obuf, 1);
				sigprocmask(SIG_UNBLOCK, &set, NULL);		// Fine sezione critica
				if(status < 1) break;
				data = realloc(data, ++n);
				strncat(data, &obuf, 1);
				if(obuf == '\n') break;
			}
			fputs(data, stdout);
			free(data);
			return 0;
		default:
			close(mypipe[0]);
			void p_handler() { int_handler(mypipe[1]); }
			exit_on_sigusr1.sa_handler = &p_handler;
			int chstatus;
			char ibuf;
			while(1) {
				sigprocmask(SIG_BLOCK, &set, NULL);
				ibuf = getc(stdin);
				write(mypipe[1], &ibuf, 1);
				sigprocmask(SIG_UNBLOCK, &set, NULL);
				if(ibuf == '\n' || ibuf == EOF)
					break;
			}
			waitpid(pid, &chstatus, 0);
			return chstatus;
	}
}

