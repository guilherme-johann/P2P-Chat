#ifndef CHAT_H // Header guard
#define CHAT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>
#include <stdbool.h> 

// Estrutura dos nós (tanto local quanto vizinhos)
typedef struct {
    char nome[20];
    int porta_local;
    struct sockaddr_in endereco;
} No;

// Estrutura do Pacote 
typedef struct {
    char timestamp[20];
    char remetente_nome[20];
    char remetente_ip[16];
    int remetente_porta;
    char dest_nome[20];
    char dest_ip[16];
    int dest_porta;
    char conteudo[256];
    bool encaminhada;         
    char intermediario[20];   // Quem encaminhou a mensagem
} Pacote;


extern No mini_DNS[2]; // Array global para armazenar os usuários e seus dados.
extern Pacote historico_mensagens[20]; // Array global para armazenar o histórico de mensagens recebidas.
extern No local;
extern int sock;


// Protótipos das funções
int carregar_perfil(char opcao, No *local, No mini_DNS[]);
int criar_socket(int porta);
void *escutar_rede(void *parametro);
void menu();
void obter_horario(char *buffer);
void preencher_pacote(Pacote *pacote, char *mensagem, No local, No destino);


#endif