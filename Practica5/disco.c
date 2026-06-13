#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define CAPACITY 1
#define VIPSTR(vip) ((vip) ? "  vip  " : "not vip")

typedef struct
{
	int id;
	int isvip; // 1 vip
	int turn;
} client_args_t;

pthread_mutex_t mutex;
pthread_cond_t cond_vip;
pthread_cond_t cond_normal;
int num_clients_inside, queueVips, vipTurn, normalTurn;

void enter_normal_client(int id, int turn)
{
	pthread_mutex_lock(&mutex);

	while (num_clients_inside >= CAPACITY || queueVips != 0 || normalTurn != turn)
		pthread_cond_wait(&cond_normal, &mutex);
	printf("Client %2d enter with normalturn %d y turn %d \n", id, normalTurn, turn);
	normalTurn++;
	num_clients_inside++;

	pthread_mutex_unlock(&mutex);
}

void enter_vip_client(int id, int turn)
{
	pthread_mutex_lock(&mutex);
	queueVips++;
	while (num_clients_inside >= CAPACITY || vipTurn != turn)
		pthread_cond_wait(&cond_vip, &mutex);
	printf("Client %2d enter with vipturn %d y turn %d \n", id, vipTurn, turn);
	vipTurn++;
	queueVips--;
	num_clients_inside++;
	pthread_mutex_unlock(&mutex);
}

void dance(int id, int isvip)
{
	printf("Client %2d (%s) dancing in disco\n", id, VIPSTR(isvip));
	sleep((rand() % 3) + 1);
}

void disco_exit(int id, int isvip)
{
	pthread_mutex_lock(&mutex);
	num_clients_inside--;
	printf("Client %2d (%s) leaves the disco\n", id, VIPSTR(isvip));

	if (queueVips != 0)
		pthread_cond_broadcast(&cond_vip);
	else
		pthread_cond_broadcast(&cond_normal);

	pthread_mutex_unlock(&mutex);
}

void *client(void *arg)
{
	client_args_t *data = (client_args_t *)arg;
	int id = data->id;
	int vip = data->isvip;
	int turn = data->turn;
	if (vip)
		enter_vip_client(id, turn);
	else
		enter_normal_client(id, turn);
	dance(id, vip);
	disco_exit(id, vip);
	pthread_exit(NULL);
}

int main(int argc, char *argv[])
{
	FILE *file;
	int numClientes, tipo, queue1 = 0, queue2 = 0;
	num_clients_inside = 0;
	queueVips = 0;
	vipTurn = 0;
	normalTurn = 0;
	if (argc != 2)
	{
		perror("ERROR: Numero de argumentos invalidos");
		exit(EXIT_FAILURE);
	}
	if ((file = fopen(argv[1], "r")) == NULL)
	{
		printf("ERROR al abrir el archivo %s", argv[1]);
		exit(EXIT_FAILURE);
	}

	if (fscanf(file, "%d", &numClientes) != 1)
	{
		perror("ERROR: al leer del archivo");
		exit(EXIT_FAILURE);
	}

	client_args_t data_clients[numClientes];
	pthread_t threads[numClientes];

	pthread_mutex_init(&mutex, NULL);
	pthread_cond_init(&cond_vip, NULL);
	pthread_cond_init(&cond_normal, NULL);

	for (int i = 0; i < numClientes; i++)
	{

		if (fscanf(file, "%d", &tipo) != 1)
		{
			perror("ERROR: al leer del archivo");
			exit(EXIT_FAILURE);
		}
		data_clients[i].id = i;
		data_clients[i].isvip = tipo;
		if (tipo)
			data_clients[i].turn = queue1++;
		else
			data_clients[i].turn = queue2++;
		pthread_create(&threads[i], NULL, client, &data_clients[i]);
	}

	for (int i = 0; i < numClientes; i++)
	{
		pthread_join(threads[i], NULL);
	}

	pthread_mutex_destroy(&mutex);
	pthread_cond_destroy(&cond_vip);
	pthread_cond_destroy(&cond_normal);
	fclose(file);

	return 0;
}
