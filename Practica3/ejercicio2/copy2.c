#include <fcntl.h>    // open, O_RDONLY, O_WRONLY, O_CREAT, O_TRUNC
#include <unistd.h>   // read, write, close, *readlink, symlink*
#include <stdio.h>    // perror, fprintf, stderr, printf
#include <stdlib.h>   // exit, EXIT_FAILURE, EXIT_SUCCESS, *malloc, free*
#include <sys/types.h> // mode_t, *struct stat*
#include <sys/stat.h> // *mode_t, struct stat, lstat, S_ISREG, S_ISLNK*

void copy_regular(char *orig, char *dest)
{
	int fd_origen, fd_destino;
	char buffer[512];
	ssize_t bytes_leidos;

	fd_origen = open(orig, O_RDONLY);
	if (fd_origen == -1)
	{
		perror("Error al abrir el archivo origen (regular)");
		exit(EXIT_FAILURE); // Ya sale
	}

	fd_destino = open(dest, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd_destino == -1)
	{
		perror("Error al abrir el archivo destino (regular)");
		close(fd_origen);
		exit(EXIT_FAILURE);
	}

	while ((bytes_leidos = read(fd_origen, buffer, sizeof(buffer))) > 0)
	{
		ssize_t bytes_escritos = write(fd_destino, buffer, bytes_leidos);
		if (bytes_escritos == -1)
		{
			perror("Error al escribir en el archivo destino (regular)");
			close(fd_origen);
			close(fd_destino);
			exit(EXIT_FAILURE);
		}
		if (bytes_escritos != bytes_leidos)
		{
			fprintf(stderr, "Error: Escritura incompleta (regular).\n");
			close(fd_origen);
			close(fd_destino);
			exit(EXIT_FAILURE);
		}
	}

	if (bytes_leidos == -1)
	{
		perror("Error al leer del archivo origen (regular)");
		close(fd_origen);
		close(fd_destino);
		exit(EXIT_FAILURE);
	}
	if (close(fd_origen) == -1)
	{
		perror("Error al cerrar el archivo origen (regular)");
		exit(EXIT_FAILURE);
	}
	if (close(fd_destino) == -1)
	{
		perror("Error al cerrar el archivo destino (regular)");
		exit(EXIT_FAILURE);
	}
}

void copy_link(char *orig, char *dest)
{
	struct stat statbuf;
	char *link_target;
	ssize_t link_size;

	// 1. Obtener información sobre el enlace simbólico original (lstat)
	if (lstat(orig, &statbuf) == -1)
	{
		perror("Error al usar lstat");
		exit(EXIT_FAILURE);
	}

	// 2. Reservar memoria para la ruta a la que apunta el enlace
	link_size = statbuf.st_size + 1; // +1 para el carácter nulo
	link_target = malloc(link_size);
	if (link_target == NULL)
	{
		perror("Error al reservar memoria");
		exit(EXIT_FAILURE);
	}

	// 3. Leer la ruta a la que apunta el enlace simbólico (readlink)
	ssize_t bytes_read = readlink(orig, link_target, link_size - 1); // -1 porque readlink no añade '\0'
	if (bytes_read == -1)
	{
		perror("Error al usar readlink");
		free(link_target); // Liberar memoria antes de salir
		exit(EXIT_FAILURE);
	}
	link_target[bytes_read] = '\0'; // Añadir el carácter nulo

	// 4. Crear el nuevo enlace simbólico (symlink)
	if (symlink(link_target, dest) == -1)
	{
		perror("Error al usar symlink");
		free(link_target); // Liberar la memoria.
		exit(EXIT_FAILURE);
	}

	free(link_target); // Liberar la memoria *después* de usar symlink
}

int main(int argc, char *argv[])
{
	if (argc < 3)
	{
		perror("Argumentos invalidos");
		exit(EXIT_FAILURE);
	}

	struct stat info;
	if (lstat(argv[1], &info) == -1)
	{
		perror("Error al usar lstat");
		exit(EXIT_FAILURE);
	}

	if (S_ISREG(info.st_mode))
		copy_regular(argv[1], argv[2]);
	else if (S_ISLNK(info.st_mode))
		copy_link(argv[1], argv[2]);
	else{
		perror("Tipo de archivo no valido \n");
		exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}
