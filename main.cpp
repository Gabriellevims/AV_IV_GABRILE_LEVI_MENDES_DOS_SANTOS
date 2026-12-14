#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Carrinho.h"

using namespace std;

int main()
{
    vector<unique_ptr<Carrinho>> carrinhos;
    vector<string> historicoSistema;
    bool encerrouPorEof = false;

    cout << "Bem-vindo ao sistema de Carrinho de Compras!\n";

    while (true)
    {
        int opcao = 0;
        exibirMenu();

        if (!lerInteiro("Escolha uma opcao: ", 0, 9, opcao))
        {
            encerrouPorEof = true;
            break;
        }

        if (opcao == 0)
        {
            cout << "Obrigado por utilizar o sistema de carrinho de compras. Ate logo!\n";
            break;
        }

        bool entradaAtiva = true;

        switch (opcao)
        {
            case 1:
                entradaAtiva = cadastrarCarrinho(carrinhos, historicoSistema);
                break;

            case 2:
                entradaAtiva = adicionarProduto(carrinhos, historicoSistema);
                break;

            case 3:
                entradaAtiva = removerProduto(carrinhos, historicoSistema);
                break;

            case 4:
                entradaAtiva = consultarTotalCarrinho(carrinhos, historicoSistema);
                break;

            case 5:
                entradaAtiva = aplicarDescontoCarrinho(carrinhos, historicoSistema);
                break;

            case 6:
                entradaAtiva = exibirUmCarrinho(carrinhos, historicoSistema);
                break;

            case 7:
                listarCarrinhos(carrinhos);
                break;

            case 8:
                entradaAtiva = exibirHistoricoCarrinho(carrinhos, historicoSistema);
                break;

            case 9:
                exibirHistoricoSistema(historicoSistema);
                break;
        }

        if (!entradaAtiva)
        {
            encerrouPorEof = true;
            break;
        }
    }

    if (encerrouPorEof)
    {
        cout << "\nEntrada encerrada. Sistema finalizado com seguranca.\n";
    }

    return 0;
}