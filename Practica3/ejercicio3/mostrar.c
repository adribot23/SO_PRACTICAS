#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

int main(int argc, char *argv[])
{

	if (argc < 3)
	{
		perror("Error Parametros invalidos");
		exit(EXIT_FAILURE);
	}

	int opt, saltos = 0;

	bool final = false;
	while ((opt = getopt(argc, argv, "n:e")) != -1)
	{
		switch (opt)
		{
		case 'n':
			saltos = atoi(optarg);

			break;
		case 'e':
			final = true;
			break;
		default:
			perror("Error Parametros desconocidos");
			exit(EXIT_FAILURE);
		}
	}

	if (optind >= argc)
	{ // Comprobamos que hay un archivo después de las opciones
		fprintf(stderr, "Error: No se especificó archivo\n");
		exit(EXIT_FAILURE);
	}
	FILE *file;
	if ((file = fopen(argv[optind], "r")) == NULL)
	{
		printf("Error al abrir %s", argv[optind]);
		exit(EXIT_FAILURE);
	}
	if (final)
	{
		if (fseek(file, -saltos, SEEK_END) == -1)
		{
			perror("Error al desplazar cursor");
			exit(EXIT_FAILURE);
		}
	}
	else if (fseek(file, saltos, SEEK_SET) == -1)
	{
		perror("Error al desplazar cursor");
		exit(EXIT_FAILURE);
	}

	char v;
	ssize_t bytes_leidos;

	while ((bytes_leidos = fread(&v, sizeof(char), 1, file)) == 1)
	{
		printf("%c", v);
	}
	return 0;
}
