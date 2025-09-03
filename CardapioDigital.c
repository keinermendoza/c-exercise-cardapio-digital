#include <stdio.h>
#include <stdbool.h>
#include <string.h>

// uso de struct segundo https://www.w3schools.com/c/c_structs.php 
/*
entidade Prato: representa um prato do cardapio
id: identificador visivel para escolha do prato e usado internamente por otras funções
nome: mostrado en terminal
valor: usado para realizar calculo de valor parcial e total do pedido
*/
struct Prato
{
    int id;
    char *nome;
    float valor;
};

/* entidade PratoPedido: representa um prato dentro do pedido do cliente
prato: referencia o prato pedido pelo cliente
quantidade: leva controle de quantas vecez o cliente inserio o prato no pedido atual
*/
struct PratoPedido
{
    struct Prato *prato;
    int quantidade;
};

/* entidade Pedido: representa o pedido total do cliente
pratos: armacena os pratos que o cliente já pedio
total: leva controle do total do pedido
tipos_de_pratos_pedidos: É CRUCIAL. serve como contador interno de quantos tipos diferentes de pratos estão no pedido. 
*/
struct Pedido
{
    struct PratoPedido pratos[5]; // o pedido tem limitação a 5 tipos de pratos
    float total;
    int tipos_de_pratos_pedidos;
};

bool adicionar_prato_ao_pedido(struct Pedido *pedido_atual, struct Prato *prato);

void exibir_pedido(struct Pedido *pedido_atual);


/* valores constantes
https://www.geeksforgeeks.org/c/c-define-preprocessor/
*/
#define COMPRA_MINIMA_PARA_GANHAR_DESCONTO 60
#define PROCENTAGEM_DE_DESCONTO 0.12

int main()  {
    /* 
    variaveis gerais de controle:
    - pedido_completo: codição principal para manter o programa en execução, quando for true a execução finaliza
    - opcao_escolhida: armacena o valor digitado pelo usuario (sem validar)
    - usuario_digitou_um_numero: ajuda a validar a entrada do usuario. usado para re-preguntar ao usuario se entrada for invalida
    - opcao_foi_achada: armacena se a busca da opcãoe escolhida pelo usuario foi achada nas opções disponiveis
    */
    bool pedido_completo = false;
    int opcao_escolhida;
    int usuario_digitou_um_numero; 
    bool opcao_foi_achada = false;


    /* inicialização do pedido em 0, consultar:
    Alok Save: https://stackoverflow.com/a/11152199
    */
    struct Pedido pedido_usuario = {0};

    // criação dos pratos
    struct Prato prato_espetinho = {1, "Espetinho de carne", 8.00};
    struct Prato prato_pastel = {2, "Pastel de carne", 6.50};
    struct Prato prato_pamonha = {3, "Pamonha", 5.00};
    struct Prato prato_pao_de_queijo = {4, "Pão de queijo", 4.50};
    struct Prato prato_hamburguer = {5, "Hambúrguer com queijo e bacon", 12.00};

    // colcoar todos os pratos no cardapio  
    struct Prato cardapio[] = {
        prato_espetinho,
        prato_pastel,
        prato_pamonha,
        prato_pao_de_queijo,
        prato_hamburguer,
    };

    // armacenar a longitude da array do cardapio. faz mais simple recorrer o cardapio num loop
    int numero_de_pratos_no_cardapio = sizeof(cardapio) / sizeof(cardapio[0]);

    // Apresentar o sistema
    printf("===== Bemvindo a nosso Restaurante =====\n");
    printf("Use as seguintes opções para fazer seu pedido\n");

    // implementar menu de opções
    do {
        printf("\n=== CARDÁPIO ===\n");

        // exibir o cardapio
        for (int i = 0; i < numero_de_pratos_no_cardapio; i++) {
            printf("%i:  R$ %.2f  ... %s\n", cardapio[i].id, cardapio[i].valor, cardapio[i].nome);
        }

        printf("\n=== ADMINISTRAR PEDIDO ===\n");
        printf("6:  Conferir pedido\n");
        printf("7:  Remover último prato do pedido\n");
        printf("8:  Encerrar pedido\n");
        printf("9:  Cancelar pedido\n");

        printf("\n=== DESCONTO ESPECIAL ===\n");
        printf("Pedidos iguais ou acima de R$ %2.d ganham 12%% de desconto", COMPRA_MINIMA_PARA_GANHAR_DESCONTO);

        printf("\nDigite o número da opção desejada: ");

        // scanf devolve 1 se leio corretamente a opcao_escolhida
        usuario_digitou_um_numero = scanf("%i", &opcao_escolhida);

        if (usuario_digitou_um_numero != 1) {
            /*
            usuario insirio caracteres não numericos
            limpar buffer usando getchar
            mais informaçaõ sobre getchar: 
            w3schools: https://www.w3schools.com/c/ref_stdio_getchar.php
            Mutlei: https://pt.stackoverflow.com/a/43698 
            */ 
            while ( getchar() != '\n' );
            printf("\n\n\n!! === ERROR === !!\n");
            printf("Só é possivel utilizar numeros. Por favor escolha uma opção valida\n");

            continue;
        }
        
        // reiniciar busca da opcão digitada pelo usuario
        opcao_foi_achada = false;

        // procar opção escolhida pelo usuario no cardapio (nos id's dos pratos)
        for (int i = 0; i < numero_de_pratos_no_cardapio; i++) {

            // se achar opção escolhida
            if (cardapio[i].id == opcao_escolhida) {
                
                // armacenar o pedido do usuario
                adicionar_prato_ao_pedido(&pedido_usuario, &cardapio[i]);
                
                // exibir pedido atual
                exibir_pedido(&pedido_usuario);

                // perguntar se deseja o agora

                opcao_foi_achada = true; // marcar busca bem-sucedida
                break; // sair do loop
            }
        }

        // se ainda oção não for achada procurar nas opções de administrção do pedido 
        if (!opcao_foi_achada) {
            switch (opcao_escolhida)
            {
            case 8:
                exibir_pedido(&pedido_usuario);


                break;
            case 9:

            default:
                break;
            }
        }

            



    } while(!pedido_completo);

    // tratamento de opções switch
    // validação de entrada

    
    // mensagem de encerramento
    printf("\n===== Foi um prazer servi-lo, volte Sempre! =====\n");


    // FIM
    return 0;
}

/* Exibe o pedido atual do cliente */
void exibir_pedido(struct Pedido *pedido_atual)
{
    printf("\n=== SEU PEDIDO ATUAL É O SEGUINTE ===\n");
    for (int i = 0; i < pedido_atual->tipos_de_pratos_pedidos; i++) {

        // armacena temporalmente o PratoPedido para facilitar a letura
        struct PratoPedido prato_atual = pedido_atual->pratos[i]; 
        
        // 
        float valor_total_prato_atual = prato_atual.prato->valor * prato_atual.quantidade;
        printf("%i  %s  R$ %.2f ... R$ %.2f\n", prato_atual.quantidade, prato_atual.prato->nome, prato_atual.prato->valor, valor_total_prato_atual);
    }

    // armacena o valor do desconto para o pedido
    float desconto = 0;

    // si o valor do pedido atinge as condições atualizar desconto
    if (pedido_atual->total >=  COMPRA_MINIMA_PARA_GANHAR_DESCONTO) {
        // atualiza o valor de desconto
        desconto = pedido_atual->total * PROCENTAGEM_DE_DESCONTO;
    }

    // armacena total da conta do pedido
    float total_a_pagar =  pedido_atual->total - desconto; 
    
    // exibir totais
    printf("TOTAL do pedido ... R$ %.2f\n", pedido_atual->total);
    printf("DESCONTO ... R$ %.2f\n", desconto);
    printf("TOTAL a pagar ... R$ %.2f\n", total_a_pagar);
}


/* agrega o prato ao pedido, atualiza a quantidade se já estiver presente devolve:
true: se o prato NÃO estava no pedido
false: se o prato já estava no pedido

Struct em funções consultar:
- geekForGeeks: 4. Passing Structure to Functions https://www.geeksforgeeks.org/c/structures-c/ 
*/
bool adicionar_prato_ao_pedido(struct Pedido *pedido_atual, struct Prato *prato) {
    
    // tentar achar o prato dentro do pedido atual do cliente
    for (int i = 0; i < pedido_atual->tipos_de_pratos_pedidos; i++) {
        if(pedido_atual->pratos[i].prato->id == prato->id){
            
            // atualizar quantidade do prato
            pedido_atual->pratos[i].quantidade++;
            
            // atualizar valor total do pedido
            pedido_atual->total += prato->valor; 
            
            // sair indicando que se atualizou a quantidade de um prato presente
            return false;
        }
    }

    /* criar o prato pedido
    IMPORTANTE: PratoPedido se cria usando a referencia a um struct Prato e NÃO o struct Prato propriamente 
    */ 
    struct PratoPedido novo_prato_pedido = {prato, 1}; 
    
    // variavel temporal para facilitar a letura
    int posicao_do_prato_no_pedido = pedido_atual->tipos_de_pratos_pedidos; 
    
    // armacenar prato pedido dentro do pedido
    pedido_atual->pratos[posicao_do_prato_no_pedido] = novo_prato_pedido; 
    
    // atualizar valor total do pedido
    pedido_atual->total += prato->valor; 
    
    // atualizar tipos_de_pratos_pedidos.
    pedido_atual->tipos_de_pratos_pedidos++; 
    
    // sair indicando que se adicionou um novo prato ao pedido
    return true;
}



