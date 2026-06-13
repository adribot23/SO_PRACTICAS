#include stdio.h
#include stdlib.h
#include unistd.h
#include signal.h
#include sys/types.h
#include sys/wait.h

// Función que ejecutará el proceso hijo
pid_t launch_command(char **argv);

// Manejador de la señal SIGALRM
void sigalrm_handler(int signum);

//Variables globales
pid_t child_pid;



pid_t launch_command(char **argv) {
	pid_t pid = fork();
	if(pid == -1){
		perror("fork");
		exit(EXIT_FAILURE);
	}
	if(pid == 0){
		//Proceso hijo
		execvp(argv[0], argv);
		perror("execvp"); //Si llega aquí, es un error.
		exit(EXIT_FAILURE);
	}
	//Proceso padre.
	return pid; //Devuelve el pid del hijo.
}
void sigalrm_handler(int signum){
	if(child_pid > 0){
		kill(child_pid, SIGKILL);
	}
}

int main(int argc, char **argv)
{
	int status;

	if (argc < 2) {
		fprintf(stderr, "Uso: %s <comando> [argumentos...]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	// 1. Instalar el manejador de SIGALRM
	struct sigaction sa;
	sa.sa_handler = sigalrm_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;

	if (sigaction(SIGALRM, &sa, NULL) == -1) {
		perror("Error al usar sigaction");
		exit(EXIT_FAILURE);
	}

	// 2. Crear el proceso hijo y ejecutar el comando
	child_pid = launch_command(&argv[1]); //Pasamos la dirección del segundo elemento.

	// 3. Programar la alarma
	alarm(5);

	// 4. Esperar al hijo
	waitpid(child_pid, &status, 0);

	// 5. Comprobar cómo terminó el hijo
	 if (WIFEXITED(status)) {
		printf("El hijo terminó normalmente con código de salida: %d\n", WEXITSTATUS(status));
	} else if (WIFSIGNALED(status)) {
		printf("El hijo terminó por una señal: %d\n", WTERMSIG(status));
	}

	return 0;
}
