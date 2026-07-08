#include "Venda.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include "sqlite3.h"

void Venda::adicionarItem(const Item& produto, int quantidade) {

    VendaItem vi;
    vi.produto    = produto;
    vi.quantidade = quantidade;
    vi.subtotal   = produto.preco * quantidade;

    itens.push_back(vi);

    total += vi.subtotal;
}

void Venda::mostrarCarrinho() const {

    std::cout << "\n";
    std::cout << std::string(62, '-') << "\n";
    std::cout << std::left
              << std::setw(5)  << "COD"
              << std::setw(25) << "PRODUTO"
              << std::setw(8)  << "QTD"
              << std::setw(10) << "UNIT"
              << "SUBTOTAL\n";
    std::cout << std::string(62, '-') << "\n";

    for (const auto& vi : itens) {
        std::cout << std::left
                  << std::setw(5)  << vi.produto.id
                  << std::setw(25) << vi.produto.nome
                  << std::setw(8)  << vi.quantidade
                  << std::setw(10) << std::fixed << std::setprecision(2) << vi.produto.preco
                  << std::fixed << std::setprecision(2) << vi.subtotal << "\n";
    }

    std::cout << std::string(62, '-') << "\n";
    std::cout << std::right << std::setw(50) << "TOTAL: R$ "
              << std::fixed << std::setprecision(2) << total << "\n\n";
}

void Venda::finalizar(Database& db) {

    // Captura data/hora atual
    time_t agora = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&agora));
    std::string dataHora(buf);

    std::cout << "\n===================================\n";
    std::cout << "\nTOTAL DA VENDA\n\nR$ "
              << std::fixed << std::setprecision(2) << total << "\n\n";

    std::cout << "Valor recebido: ";
    std::string sr;
    std::getline(std::cin, sr);
    recebido = std::stod(sr);

    troco = recebido - total;

    std::cout << "\nTroco:\n\nR$ " << std::fixed << std::setprecision(2) << troco << "\n";

    // Persiste venda (sem cliente_id por simplicidade — pode ser 0)
    std::string sqlVenda =
        "INSERT INTO venda (data, cliente_id, total, recebido, troco) VALUES ('"
        + dataHora + "', 0, "
        + std::to_string(total) + ", "
        + std::to_string(recebido) + ", "
        + std::to_string(troco) + ");";

    if (!db.executar(sqlVenda)) {
        std::cout << "\nErro ao salvar venda.\n";
        return;
    }

    int vendaId = static_cast<int>(sqlite3_last_insert_rowid(db.get()));

    // Persiste cada venda_item e atualiza estoque
    for (const auto& vi : itens) {

        std::string sqlItem =
            "INSERT INTO venda_item (venda_id, item_id, quantidade, preco, subtotal) VALUES ("
            + std::to_string(vendaId) + ", "
            + std::to_string(vi.produto.id) + ", "
            + std::to_string(vi.quantidade) + ", "
            + std::to_string(vi.produto.preco) + ", "
            + std::to_string(vi.subtotal) + ");";

        db.executar(sqlItem);

        std::string sqlEstoque =
            "UPDATE item SET estoque = estoque - "
            + std::to_string(vi.quantidade)
            + " WHERE id=" + std::to_string(vi.produto.id) + ";";

        db.executar(sqlEstoque);
    }

    std::cout << "\nVenda concluída com sucesso.\n";
}
