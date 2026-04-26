#include "chat.h"

// Ok
int criar_socket(int porta) {
    
    int socket_id;
    struct sockaddr_in serv; // Struct padrão que armazena as infos que o SO e o roteador precisam para passar os pacotes.
    
    // Cria o socket com padrão de endereços IPv4, tipo datagrama e protocolo padrão: UDP.
    if ((socket_id = socket(AF_INET, SOCK_DGRAM, 0)) < 0) { 
        perror("Erro ao criar socket");
        exit(1);
    }
    // Definição da estrutura de endereço do socket.
    serv.sin_family = AF_INET; // Padrão IPv4.
    serv.sin_addr.s_addr = INADDR_ANY; // Aceita conexões de qualquer placa de rede.
    serv.sin_port = htons(porta); // Converte o número da porta para a linguagem da rede (big-endian).

    if (bind(socket_id, (struct sockaddr *)&serv, sizeof(serv)) < 0) { // Bind para vincular o socket a um endereço e porta específicos.
        perror("Erro no bind");
        exit(1);
    }
    
    return socket_id; // Retorna o ID do socket criado depois de já ter feito o bind.
}
// Ok
int carregar_perfil(char opcao, No *local, No mini_DNS[]) {
    
    // Limpeza do nó local e dos nós do mini_DNS, setando os bytes para 0.
    memset(local, 0, sizeof(No)); 
    memset(mini_DNS, 0, sizeof(No) * 2);
    
    switch(opcao) {
        
        case 'A': 
        
        strcpy(local->nome, "Los Angeles"); // Seta o usuário local.
        local->porta_local = 5001;
        local->endereco.sin_addr.s_addr = inet_addr("127.0.0.1");
         
        strcpy(mini_DNS[0].nome, "Santa Barbara"); // Seta o primeiro vizinho.
        mini_DNS[0].endereco.sin_family = AF_INET;
        mini_DNS[0].endereco.sin_port = htons(5002);
        mini_DNS[0].endereco.sin_addr.s_addr = inet_addr("127.0.0.1");

        strcpy(mini_DNS[1].nome, "Stanford"); // Seta o segundo vizinho.
        mini_DNS[1].endereco.sin_family = AF_INET;
        mini_DNS[1].endereco.sin_port = htons(5003);
        mini_DNS[1].endereco.sin_addr.s_addr = inet_addr("127.0.0.1");

        break;

        case 'B':

        strcpy(local->nome, "Santa Barbara");
        local->porta_local = 5002;
        local->endereco.sin_addr.s_addr = inet_addr("127.0.0.1");

        strcpy(mini_DNS[0].nome, "Los Angeles");
        mini_DNS[0].endereco.sin_family = AF_INET;
        mini_DNS[0].endereco.sin_port = htons(5001);
        mini_DNS[0].endereco.sin_addr.s_addr = inet_addr("127.0.0.1");

        strcpy(mini_DNS[1].nome, "Stanford");
        mini_DNS[1].endereco.sin_family = AF_INET;
        mini_DNS[1].endereco.sin_port = htons(5003);
        mini_DNS[1].endereco.sin_addr.s_addr = inet_addr("127.0.0.1");

        break;

        case 'C':

        strcpy(local->nome, "Stanford");
        local->porta_local = 5003;
        local->endereco.sin_addr.s_addr = inet_addr("127.0.0.1");

        strcpy(mini_DNS[0].nome, "Los Angeles");
        mini_DNS[0].endereco.sin_family = AF_INET;
        mini_DNS[0].endereco.sin_port = htons(5001);
        mini_DNS[0].endereco.sin_addr.s_addr = inet_addr("127.0.0.1");

        strcpy(mini_DNS[1].nome, "Santa Barbara");
        mini_DNS[1].endereco.sin_family = AF_INET;
        mini_DNS[1].endereco.sin_port = htons(5002);
        mini_DNS[1].endereco.sin_addr.s_addr = inet_addr("127.0.0.1");

        break;
    }
    return local->porta_local; // Retorna o número da porta local para a criar socket.
}
// Ok
void *escutar_rede(void *parametro) {
    
    Pacote recebido; // Estrutura para armazenar o pacote recebido.
    struct sockaddr_in remetente; // Estrutura para guardar os dados de quem enviou a mensagem.
    socklen_t tamanho_remetente = sizeof(remetente); // Armazena o tamanho da estrutura de dados de quem enviou a mensagem.

    while(1) {
        // Trava aqui até receber um pacote.
        recvfrom(sock, &recebido, sizeof(Pacote), 0, (struct sockaddr *)&remetente, &tamanho_remetente);
        // Quando receber, armazena o pacote recebido no histórico de mensagens, que é um array de pacotes.
        for (int i = 0; i < 20; i++) {
            if (historico_mensagens[i].timestamp[0] == '\0') { // Verifica o primeiro campo do pacote em que está iterando, para saber se está vazio.
                historico_mensagens[i] = recebido; // Armazena o pacote recebido no primeiro espaço vazio encontrado.
                break;
            }
        }
        // Inicia a exibição da mensagem.
        printf("\n\n--- MENSAGEM ENVIADA ÀS [%s] ---", recebido.timestamp);
        // Exibe o nome do intermediário se for encaminhada.
        if (recebido.encaminhada){
            printf("\n--> ENCAMINHADA POR: %s", recebido.intermediario);
        } 
        // Exibe os dados do remetente, destinatário e conteúdo da mensagem.
        printf("\nDe: %s - %s:%d \nPara: %s - %s:%d\nMensagem: %s\n-----------------------------\n", recebido.remetente_nome, recebido.remetente_ip, recebido.remetente_porta, recebido.dest_nome, recebido.dest_ip, recebido.dest_porta, recebido.conteudo);
        
        printf("\n--- ARPANET V147.0 ---");
        printf("\n--- Usuário logado: %s ---", local.nome);
        printf("\n1. Enviar nova mensagem \n2. Exibir conversa  \nEscolha: ");

        fflush(stdout); // Força a exibição no terminal.

    }
}
// Ok
void menu() {
    
    while(1) { // Loop de exibição do menu.
        
        int escolha; 
        printf("\n--- ARPANET V147.0 ---");
        printf("\n--- Usuário logado: %s ---", local.nome);
        printf("\n1. Enviar nova mensagem \n2. Exibir conversa  \nEscolha: ");
        scanf("%d", &escolha);
        
        switch(escolha) {
        
            case 1: // Fluxo de envio de mensagens.
    
                int destinatario;
                printf("\nPara quem você deseja enviar a mensagem? \n1. %s \n2. %s \nEscolha: ", mini_DNS[0].nome, mini_DNS[1].nome);
                scanf("%d", &destinatario);

                Pacote pacote;
                char mensagem[256];
                printf("\nDigite aqui a mensagem (Pressione Enter para enviar quando terminar): "); 
                scanf(" %[^\n]", mensagem); // Expressão regular para ler mensagens com espaço, até um enter (\n).

                preencher_pacote(&pacote, mensagem, local, mini_DNS[destinatario - 1]); // Preenchimento do pacote que será enviado.
    
                sendto(sock, &pacote, sizeof(Pacote), 0, (struct sockaddr *)&mini_DNS[destinatario - 1].endereco, sizeof(mini_DNS[destinatario - 1].endereco)); // Envio do pacote para o destinatário selecionado antes.

                printf("\nMensagem enviada para %s com sucesso!\n", mini_DNS[destinatario - 1].nome);

                break;

            case 2: // Fluxo de exibição do histórico de mensagens.

                int conversa;
                printf("\nQual conversa você deseja exibir? \n1. %s \n2. %s \nEscolha: ", mini_DNS[0].nome, mini_DNS[1].nome);
                scanf("%d", &conversa);

                printf("\n--- CONVERSA COM %s ---\n", mini_DNS[conversa - 1].nome);
                for (int i = 0; i < 20; i++) {

                    if (historico_mensagens[i].encaminhada && strcmp(historico_mensagens[i].intermediario, mini_DNS[conversa - 1].nome) == 0) {
                        // Se for uma mensagem encaminhada e o intermediário for o da conversa selecionada, exibe a mensagem com uma formatação diferente, informando o encaminhamento.
                        printf("\nID %d - MENSAGEM ENCAMINHADA ÀS [%s] || POR %s - %s:%d", i + 1, historico_mensagens[i].timestamp, historico_mensagens[i].intermediario, historico_mensagens[i].dest_ip, historico_mensagens[i].dest_porta);
                        printf("\nDe: %s - %s:%d \nPara: %s - %s:%d\nMensagem: %s\n-----------------------------\n", historico_mensagens[i].remetente_nome, historico_mensagens[i].remetente_ip, historico_mensagens[i].remetente_porta, historico_mensagens[i].dest_nome, historico_mensagens[i].dest_ip, historico_mensagens[i].dest_porta, historico_mensagens[i].conteudo);

                    } else if (strcmp(historico_mensagens[i].remetente_nome, mini_DNS[conversa - 1].nome) == 0 && (strcmp(historico_mensagens[i].dest_nome, local.nome) == 0)) {
                        // Se for uma mensagem original, o remetente for o selecionado e o destinatário for o usuário logado, exibe com a formatação normal.
                        printf("\nID %d - MENSAGEM ENVIADA ÀS [%s] || POR %s - %s:%d", i + 1, historico_mensagens[i].timestamp, historico_mensagens[i].remetente_nome, historico_mensagens[i].remetente_ip, historico_mensagens[i].remetente_porta);
                        printf("\nMENSAGEM: %s\n", historico_mensagens[i].conteudo);

                    }
                }
                // Fluxo de encaminhamento.
                int opcao_encaminhamento;
                printf("\nInforme o ID da mensagem que deseja encaminhar, ou 0 para voltar ao menu: ");
                scanf("%d", &opcao_encaminhamento); // Lê o ID da mensagem que o usuário quer encaminhar.

                if(opcao_encaminhamento > 0 && opcao_encaminhamento <= 20) {
                    
                    int posicao_mensagem = opcao_encaminhamento - 1; // Ajuste do ID para o índice da mensagem no array.

                    int id_repasse;
                    printf("\nPara quem você deseja encaminhar a mensagem? \n1. %s \n2. %s \nEscolha: ", mini_DNS[0].nome, mini_DNS[1].nome);
                    scanf("%d", &id_repasse); // Lê o ID do destinatário para quem o usuário deseja encaminhar.

                    Pacote repasse = historico_mensagens[posicao_mensagem]; // Copia os dados da mensagem selecionada, para o pacote que será encaminhado.
                    repasse.encaminhada = true; // Atualiza a variável que informa se a mensagem é encaminhada ou não.
                    strcpy(repasse.intermediario, local.nome); // Copia o nome do usuário que está encaminhando para o campo <intermediario> no pacote.
                    // Envia o pacote com a cópia da mensagem e flag de encaminhado ativada.
                    sendto(sock, &repasse, sizeof(Pacote), 0, (struct sockaddr *)&mini_DNS[id_repasse - 1].endereco, sizeof(mini_DNS[id_repasse - 1].endereco));

                    printf("\nMensagem encaminhada para %s com sucesso!\n", mini_DNS[id_repasse - 1].nome);

                } else if (opcao_encaminhamento == 0) { // Critério para voltar ao menu.
                    printf("\nVoltando ao menu...\n"); 
                } else {
                    printf("\nErro ao encaminhar.\n");
                }
                
                break;

            default:
                printf("XXX -> Informe uma opção válida <- XXX\n");
        }
    }
}
// Ok
void obter_horario(char *buffer) {
    time_t tempo_segundos = time(NULL); // Salva o horário atual na variável (em segundos desde 1970)
    struct tm *tempo_estruturado = localtime(&tempo_segundos); // Converte os segundos e salva em uma estrutura com hora, minuto, dia, etc.
    strftime(buffer, 20, "%d/%m/%Y %H:%M:%S", tempo_estruturado); // Busca os parâmetros solicitados aonde tempo_estruturado aponta e salvar no buffer
}
// Ok
void preencher_pacote(Pacote *pacote, char *mensagem, No local, No destino) {
    
    obter_horario(pacote->timestamp); // Usa a função de horário para pegar o timestamp.
    strcpy(pacote->remetente_nome, local.nome); // Copia o nome do Nó que está enviando a mensagem para o campo remetente.
    strcpy(pacote->remetente_ip, inet_ntoa(local.endereco.sin_addr)); // Copia o IP do remetente para o campo do remetente.
    pacote->remetente_porta = local.porta_local; // Copia a porta do Nó que está enviando a mensagem para o campo remetente_porta.
    strcpy(pacote->conteudo, mensagem); // Copia o conteúdo da mensagem.
    strcpy(pacote->dest_nome, destino.nome); // Copia o nome do destino para o campo do destinatário.
    strcpy(pacote->dest_ip, inet_ntoa(destino.endereco.sin_addr)); // Copia o IP do destino para o campo do destinatário.
    pacote->dest_porta = ntohs(destino.endereco.sin_port); // Copia a porta do destino para o campo do destinatário.
    pacote->encaminhada = false; // Toda mensagem nova é original por padrão.
    strcpy(pacote->intermediario, ""); // E inicialmente, não possui intermediário.
}



