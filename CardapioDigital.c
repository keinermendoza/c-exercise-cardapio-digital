#include <stdio.h>
#include <stdbool.h>
#include <string.h>

// uso de struct conforme: https://www.w3schools.com/c/c_structs.php 
/*
Entidade Prato: representa um prato do cardápio
id: identificador visível para escolha do prato e usado internamente por outras funções
nome: mostrado no terminal
valor: usado para realizar o cálculo do valor parcial e total do pedido
*/
struct Prato
{
    int id;
    char *nome;
    float valor;
};

/* Entidade PratoPedido: representa um prato dentro do pedido do cliente
prato: referência ao prato pedido pelo cliente
quantidade: controla quantas vezes o cliente inseriu o prato no pedido atual
*/
struct PratoPedido
{
    struct Prato *prato;
    int quantidade;
};

/* Entidade Pedido: representa o pedido total do cliente
pratos: armazena os pratos que o cliente já pediu
total: controla o valor total do pedido
tipos_de_pratos_pedidos: É CRUCIAL. Serve como contador interno de quantos tipos diferentes de pratos estão no pedido. 
*/
struct Pedido
{
    struct PratoPedido pratos[5]; // o pedido tem limitação a 5 tipos de pratos
    float total;
    int tipos_de_pratos_pedidos;
};


/* Valores constantes
https://www.geeksforgeeks.org/c/c-define-preprocessor/
*/
#define COMPRA_MINIMA_PARA_GANHAR_DESCONTO 40
#define PROCENTAGEM_DE_DESCONTO 0.12
#define OPCAO_MENU_ADMINISTRACAO 9

bool adicionar_prato_ao_pedido(struct Pedido *pedido_atual, struct Prato *prato);
void exibir_pedido(struct Pedido *pedido_atual);
bool administrar_pedido(struct Pedido *pedido_atual);
void limpar_terminal(void);


int main()  {
    /* 
    Variáveis gerais de controle:
    - encerrar_programa: condição principal para manter o programa em execução. Quando for true, a execução finaliza
    - opcao_escolhida: armazena o valor digitado pelo usuário (sem validar)
    - usuario_digitou_um_numero: ajuda a validar a entrada do usuário. Usado para perguntar novamente se a entrada for inválida
    - opcao_foi_achada: armazena se a opção escolhida pelo usuário foi encontrada nas opções disponíveis
    */
    bool encerrar_programa = false;
    int opcao_escolhida;
    int usuario_digitou_um_numero; 
    bool opcao_foi_achada = false;


    /* Inicialização do pedido em 0. Consultar:
    Alok Save: https://stackoverflow.com/a/11152199
    */
    struct Pedido pedido_usuario = {0};

    // criação dos pratos
    struct Prato prato_espetinho = {1, "Espetinho de carne", 12.00};
    struct Prato prato_pastel = {2, "Pastel de carne", 8.50};
    struct Prato prato_pamonha = {3, "Pamonha", 7.00};
    struct Prato prato_pao_de_queijo = {4, "Pão de queijo", 6};
    struct Prato prato_hamburguer = {5, "Hambúrguer com queijo e bacon", 20.00};

    // colocar todos os pratos no cardápio 
    struct Prato cardapio[] = {
        prato_espetinho,
        prato_pastel,
        prato_pamonha,
        prato_pao_de_queijo,
        prato_hamburguer,
    };

    // armazenar o tamanho do array do cardápio. Facilita percorrer o cardápio em um loop
    int numero_de_pratos_no_cardapio = sizeof(cardapio) / sizeof(cardapio[0]);

    // Apresentar o sistema
    printf("\nBem-vindo ao nosso Restaurante Digital!");

    do {
        printf("\nUse as seguintes opções para fazer seu pedido ou administrá-lo:\n");

        printf("\n=== OPÇÕES ===\n");

        // exibir o cardapio
        for (int i = 0; i < numero_de_pratos_no_cardapio; i++) {
            printf("%i:  R$ %.2f  ... %s\n", cardapio[i].id, cardapio[i].valor, cardapio[i].nome);
        }

        printf("%d: Administrar Pedido \n", OPCAO_MENU_ADMINISTRACAO);
        printf("\nOFERTA DE DESCONTO ESPECIAL:\n");
        printf("*Pedidos iguais ou acima de R$ %2.d ganham 12%% de desconto\n\n", COMPRA_MINIMA_PARA_GANHAR_DESCONTO);
        printf("\nDigite o número da opção desejada e pressione Enter para continuar: ");

        // scanf devolve 1 se ler corretamente a opcao_escolhida
        usuario_digitou_um_numero = scanf("%i", &opcao_escolhida);

        if (usuario_digitou_um_numero != 1) {
            /*
            Usuário inseriu caracteres não numéricos.
            Limpar buffer usando getchar.
            Mais informações sobre getchar: 
            w3schools: https://www.w3schools.com/c/ref_stdio_getchar.php
            Mutlei: https://pt.stackoverflow.com/a/43698 
            */ 
            while ( getchar() != '\n' );
            limpar_terminal();
            printf("ERRO !!!\n");
            printf("Só é possível utilizar números. Por favor, escolha uma opção válida\n");

            continue;
        }
        
        // reiniciar a busca da opção digitada pelo usuário
        opcao_foi_achada = false;

        // procurar a opção escolhida pelo usuário no cardápio (nos ids dos pratos)
        for (int i = 0; i < numero_de_pratos_no_cardapio; i++) {

            // se achar a opção escolhida
            if (cardapio[i].id == opcao_escolhida) {
                
                // armazenar o pedido do usuario
                adicionar_prato_ao_pedido(&pedido_usuario, &cardapio[i]);
                
                limpar_terminal();
                exibir_pedido(&pedido_usuario);

                // perguntar se deseja encerrar agora
                encerrar_programa = administrar_pedido(&pedido_usuario);

                opcao_foi_achada = true; // marcar busca bem-sucedida
                break; // sair do loop
            }
        }

        // se a opção não for achada, procurar nas opções de administração do pedido 
        if (!opcao_foi_achada) {

            // se a opção escolhida é "Administrar Pedido"
            if (opcao_escolhida == OPCAO_MENU_ADMINISTRACAO) {
                limpar_terminal();
                encerrar_programa = administrar_pedido(&pedido_usuario);
            } else { 
                // a opção escolhida não faz parte das opções válidas
                limpar_terminal();                
                printf("ERRO !!!\n");
                printf("Não foi possível encontrar a opção %i, por favor, escolha uma opção válida\n\n", opcao_escolhida);
            }
        } 
        

    } while(!encerrar_programa);

    // mensagem de encerramento
    printf("\n===== Pedido =====\n");
    exibir_pedido(&pedido_usuario);
    printf("Volte sempre!\n");

    // FIM
    return 0;
}

/* Exibe o pedido atual do cliente */
void exibir_pedido(struct Pedido *pedido_atual)
{
    printf("***************************************\n");
    printf("*\n");
    printf("*  SEU PEDIDO\n");
    printf("*\n");

    for (int i = 0; i < pedido_atual->tipos_de_pratos_pedidos; i++) {

        // armazena temporariamente o PratoPedido para facilitar a leitura
        struct PratoPedido prato_atual = pedido_atual->pratos[i]; 
        
        float valor_total_prato_atual = prato_atual.prato->valor * prato_atual.quantidade;
        printf("*  %iunid  %s ... R$ %.2f\n", prato_atual.quantidade, prato_atual.prato->nome, valor_total_prato_atual);
    }

    // armazena o valor do desconto para o pedido
    float desconto = 0;

     // se o valor do pedido atingir as condições, atualizar desconto
    if (pedido_atual->total >=  COMPRA_MINIMA_PARA_GANHAR_DESCONTO) {
        // atualiza o valor do desconto
        desconto = pedido_atual->total * PROCENTAGEM_DE_DESCONTO;
    }

    // armazena o total da conta do pedido
    float total_a_pagar =  pedido_atual->total - desconto; 
    
    // exibir totais
    printf("*\n");
    printf("*  TOTAL sem desconto ......... R$ %.2f\n", pedido_atual->total);
    printf("*  DESCONTO ................... R$ %.2f\n", desconto);
    printf("*  TOTAL do pedido ............ R$ %.2f\n", total_a_pagar);
    printf("*\n");
    printf("***************************************\n");

}

/* Adiciona o prato ao pedido, atualiza a quantidade se já estiver presente e devolve:
true: se o prato NÃO estava no pedido
false: se o prato já estava no pedido

Struct em funções. Consultar:
- GeeksforGeeks: 4. Passing Structure to Functions https://www.geeksforgeeks.org/c/structures-c/ 
*/
bool adicionar_prato_ao_pedido(struct Pedido *pedido_atual, struct Prato *prato) {
    
     // tentar achar o prato dentro do pedido atual do cliente
    for (int i = 0; i < pedido_atual->tipos_de_pratos_pedidos; i++) {
        if(pedido_atual->pratos[i].prato->id == prato->id){
            
            // atualizar quantidade do prato
            pedido_atual->pratos[i].quantidade++;
            
            // atualizar valor total do pedido
            pedido_atual->total += prato->valor; 
            
            // sair indicando que foi atualizada a quantidade de um prato já presente
            return false;
        }
    }

    /* Criar o prato pedido
    IMPORTANTE: PratoPedido é criado usando a referência a um struct Prato e NÃO o struct Prato propriamente 
    */ 
    struct PratoPedido novo_prato_pedido = {prato, 1}; 
    
    // variável temporária para facilitar a leitura
    int posicao_do_prato_no_pedido = pedido_atual->tipos_de_pratos_pedidos; 
    
    // armazenar prato pedido dentro do pedido
    pedido_atual->pratos[posicao_do_prato_no_pedido] = novo_prato_pedido; 
    
    // atualizar valor total do pedido
    pedido_atual->total += prato->valor; 
    
    // atualizar tipos_de_pratos_pedidos.
    pedido_atual->tipos_de_pratos_pedidos++; 
    
    // sair indicando que foi adicionado um novo prato ao pedido
    return true;
}

/* Exibe menu secundário para continuar comprando ou finalizar o pedido
Implementa a mesma lógica que o loop principal em main.
Devolve um bool que é usado em main para determinar se o loop principal deve ou não finalizar.
*/
bool administrar_pedido(struct Pedido *pedido_atual) {
    bool encerrar_programa = false;
    bool encerrar_funcao = false;

    int opcao_escolhida;
    int usuario_digitou_um_numero; 
    bool opcao_foi_achada = false;

    do {
        printf("\nADMINISTRAÇÃO DE PEDIDO\n");
        printf("\n=== OPÇÕES ===\n");
        printf("1: Continuar Comprando\n");
        printf("2: Exibir Pedido\n");
        printf("3: Finalizar Pedido\n\n\n");
        printf("Digite o número da opção desejada e pressione Enter para continuar: ");

        usuario_digitou_um_numero = scanf("%i", &opcao_escolhida);
        printf("\n");

        if (usuario_digitou_um_numero != 1) {
            while ( getchar() != '\n' );
            limpar_terminal();
            printf("ERRO !!!\n");
            printf("Só é possível utilizar números. Por favor, escolha uma opção válida\n");
            continue;
        }
        
        switch (opcao_escolhida)
        {
        case 1:
            limpar_terminal();
            printf("Exibindo Cardápio...\n");
            encerrar_funcao = true;
            encerrar_programa = false;
            break;
        case 2:
            limpar_terminal();
            printf("Exibindo Pedido...\n\n");
            exibir_pedido(pedido_atual);
            encerrar_funcao = false;
            encerrar_programa = false;
            break;
        case 3:
            limpar_terminal();
            printf("Encerrando Pedido...\n\n");
            encerrar_funcao = true;
            encerrar_programa = true;
            break;
        default:
            limpar_terminal();
            printf("ERRO !!!\n");
            printf("Não foi possível encontrar a opção %i, por favor, escolha uma opção válida\n", opcao_escolhida);
            break;
        }
    } while (!encerrar_funcao);

    return encerrar_programa;
    
}

/* Separa o conteúdo atual do anterior imprimindo 100 linhas em branco */
void limpar_terminal(void) {
    for (int i = 0; i < 100; i++) printf("\n");
}

