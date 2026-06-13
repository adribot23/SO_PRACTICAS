#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>
#include <errno.h>

/* Forward declaration */
int get_size_dir(char *fname, size_t *blocks);

/* Gets in the blocks buffer the size of file fname using lstat. If fname is a
 * directory get_size_dir is called to add the size of its contents.
 */
int get_size(char *fname, size_t *blocks)
{
	struct stat statbuf;

	// 1. Obtener información sobre el archivo/directorio (lstat)
	if (lstat(fname, &statbuf) == -1)
	{
		perror("Error al usar lstat");
		return -1; // Indicar error
	}

	// 2. Si es un archivo regular, añadir su tamaño a *blocks
	if (S_ISREG(statbuf.st_mode))
	{
		*blocks += statbuf.st_blocks;
		return 0; // Éxito
	}

	// 3. Si es un directorio, llamar a get_size_dir
	if (S_ISDIR(statbuf.st_mode))
	{
		return get_size_dir(fname, blocks);
	}
	// 4. Ignoramos otros tipos.
	return 0; // Éxito (no es un error, simplemente lo ignoramos)
}

/* Gets the total number of blocks occupied by all the files in a directory. If
 * a contained file is a directory a recursive call to get_size_dir is
 * performed. Entries . and .. are conveniently ignored.
 */
int get_size_dir(char *dname, size_t *blocks)
{
	DIR *dir;
	struct dirent *entry;
	char path[1024];  // Buffer para construir rutas completas
	int ret_code = 0; // Para indicar si ha habido un error.

	// 1. Abrir el directorio
	dir = opendir(dname);
	if (dir == NULL)
	{
		perror("Error al abrir el directorio");
		return -1; // Indicar error
	}

	// 2. Leer las entradas del directorio
	errno = 0; // Inicializar errno antes de readdir
	while ((entry = readdir(dir)) != NULL)
	{
		// 3. Ignorar "." y ".."
		if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0)
		{

			// 4. Construir la ruta completa del archivo/subdirectorio
			snprintf(path, sizeof(path), "%s/%s", dname, entry->d_name);

			// 5. Llamar recursivamente a get_size
			if (get_size(path, blocks) == -1)
			{
				ret_code = -1; // Si la llamada recursiva falla.
			}
		}
	}
	// Comprobar si readdir ha fallado.
	if (errno != 0)
	{
		perror("Error al leer el directorio");
		ret_code = -1;
	}

	// 6. Cerrar el directorio
	if (closedir(dir) == -1)
	{
		perror("Error al cerrar el directorio");
		ret_code = -1;
	}
	return ret_code;
}

/* Processes all the files in the command line calling get_size on them to
 * obtain the number of 512 B blocks they occupy and prints the total size in
 * kilobytes on the standard output
 */
int main(int argc, char *argv[])
{
	size_t numKb;
	int ret_code = 0;

	if (argc < 2)
	{
		perror("Argumentos invalidos");
		exit(EXIT_FAILURE);
	}
	for (int i = 1; i < argc; i++)
	{
		numKb = 0;
		if (get_size(argv[i], &numKb) == -1)
		{
			printf("get_size fallo para %s\n", argv[i]);
			ret_code = -1; // Si ha habido fallo, lo guarda.
			continue;	   // Saltar a la siguiente iteracion del bucle sin ejecutar el codigo posterior
		}
		// Dividimos entre dos porque statbuf.st_blocks devuelve numero de bloques de 512 B y queremos saber los KB
		printf("%zuK %s\n", numKb / 2, argv[i]); 

	return 0;
}
