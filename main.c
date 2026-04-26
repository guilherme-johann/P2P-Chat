#include "chat.h"

No mini_DNS[2]; // Array global para armazenar os usuários e seus dados.
Pacote historico_mensagens[20]; // Array global para armazenar o histórico de mensagens recebidas.
No local;
int sock; // Variável global para armazenar o ID do socket.

int main() {

    pthread_t thread_id;
    char opcao;

    printf("Escolha seu perfil (A, B ou C): ");
    scanf(" %c", &opcao);

    sock = criar_socket(carregar_perfil(opcao, &local, mini_DNS));

    // Criação da thread de escuta passando o socket como argumento direto na função.
    pthread_create(&thread_id, NULL, escutar_rede, NULL);

    menu();

    return 0;
}
