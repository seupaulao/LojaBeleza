#include "Caixa.h"
#include "Item.h"
#include "Venda.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>

void Caixa::abrir(Database& db) {

    std::cout << "\n==================================\n";
    std::cout << "            CAIXA\n";
    std::cout << "==================================\n";
    std::cout << "Código ou nome do produto\n";
    std::cout << "(. Finalizar venda)\n\n";

    Venda venda;

    while (true) {

        std::cout << "Produto: ";
        std::string pesquisa;
        std::getline(std::cin, pesquisa);

        if (pesquisa == ".")
            break;

        if (pesquisa.empty())
            continue;

        Item produto;
        bool encontrado = false;

        // Tenta localizar por código numérico primeiro
        bool ehNumero = !pesquisa.empty() && std::all_of(pesquisa.begin(), pesquisa.end(), ::isdigit);

        if (ehNumero)
            encontrado = produto.localizarPorCodigo(db, std::stoi(pesquisa));

        if (!encontrado)
            encontrado = produto.localizarPorNome(db, pesquisa);

        if (!encontrado) {
            std::cout << "Produto não encontrado.\n\n";
            continue;
        }

        std::cout << ">> " << produto.nome << " — R$ "
                  << std::fixed << std::setprecision(2) << produto.preco << "\n";

        std::cout << "Quantidade: ";
        std::string sqtd;
        std::getline(std::cin, sqtd);

        if (sqtd.empty()) continue;

        int qtd = std::stoi(sqtd);

        venda.adicionarItem(produto, qtd);
        venda.mostrarCarrinho();
    }

    if (venda.itens.empty()) {
        std::cout << "\nNenhum item na venda. Caixa encerrado.\n";
        return;
    }

    venda.finalizar(db);
}
