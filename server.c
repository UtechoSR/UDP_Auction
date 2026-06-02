#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORTA 12345
#define TAM_BUFFER 1024

int main() {
    int s;
    struct sockaddr_in servidor, cliente;
    socklen_t c_tamanho = sizeof(cliente);
    char buffer[TAM_BUFFER];
    int bytes_recebidos;

    // 1. Criar o Socket UDP (SOCK_DGRAM)
    if ((s = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Nao foi possivel criar o socket");
        return 1;
    }
    printf("Socket criado com sucesso.\n");

    // 2. Preparar a estrutura sockaddr_in
    memset(&servidor, 0, sizeof(servidor));
    servidor.sin_family = AF_INET;         // IPv4
    servidor.sin_addr.s_addr = INADDR_ANY; // Ouvir em qualquer IP da máquina
    servidor.sin_port = htons(PORTA);      // Porta do servidor (Network Byte Order)

    // 3. Vincular (Bind) o socket à porta
    if (bind(s, (struct sockaddr *)&servidor, sizeof(servidor)) < 0) {
        perror("Erro no Bind");
        close(s);
        return 1;
    }
    printf("Bind concluido. Servidor aguardando dados na porta %d...\n", PORTA);

    // 4. Loop de recebimento de dados
    while (1) {
        // Limpa o buffer preenchendo com zeros
        memset(buffer, 0, TAM_BUFFER);

        // Bloqueia o programa até receber uma mensagem
        bytes_recebidos = recvfrom(s, buffer, TAM_BUFFER, 0, (struct sockaddr *)&cliente, &c_tamanho);
        
        if (bytes_recebidos < 0) {
            perror("Erro ao receber dados");
            break;
        }

        // Exibe a mensagem recebida no console
        printf("Mensagem recebida: %s\n", buffer);
    }

    // 5. Fechar o socket
    close(s);

    return 0;
}
