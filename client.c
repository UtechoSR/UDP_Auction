#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define IP_SERVIDOR "127.0.0.1" // IP Local (Loopback)
#define PORTA 12345
#define TAM_BUFFER 1024

int main() {
    int s;
    struct sockaddr_in servidor;
    char mensagem[TAM_BUFFER];

    // 1. Criar o Socket UDP (SOCK_DGRAM)
    if ((s = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Nao foi possivel criar o socket");
        return 1;
    }

    // 2. Configurar o endereço do servidor de destino
    memset(&servidor, 0, sizeof(servidor));
    servidor.sin_family = AF_INET;
    servidor.sin_port = htons(PORTA);
    
    // Converte o IP em texto (127.0.0.1) para formato binário de rede
    if (inet_pton(AF_INET, IP_SERVIDOR, &servidor.sin_addr) <= 0) {
        perror("Endereco IP invalido ou nao suportado");
        close(s);
        return 1;
    }

    // 3. Pegar texto do usuário e enviar
    printf("Digite uma mensagem para o servidor: ");
    if (fgets(mensagem, TAM_BUFFER, stdin) != NULL) {
        
        // Remove a quebra de linha (\n) que o fgets joga no final da string
        mensagem[strcspn(mensagem, "\n")] = 0;

        // Envia a mensagem para o servidor
        int bytes_enviados = sendto(s, mensagem, strlen(mensagem), 0, 
                                    (struct sockaddr *)&servidor, sizeof(servidor));
        
        if (bytes_enviados < 0) {
            perror("Falha ao enviar dados");
        } else {
            printf("Mensagem enviada com sucesso (%d bytes)!\n", bytes_enviados);
        }
    }

    // 4. Fechar o socket
    close(s);
    return 0;
}
