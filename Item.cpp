#include "Item.h"
#include <iostream>
#include <iomanip>
#include "sqlite3.h"

void Item::inserir(Database& db) {

    std::cout << "\nNome.............: ";
    std::getline(std::cin, nome);

    std::cout << "Marca............: ";
    std::getline(std::cin, marca);

    std::cout << "Preço............: ";
    std::string sp;
    std::getline(std::cin, sp);
    preco = std::stod(sp);

    std::cout << "Estoque..........: ";
    std::string se;
    std::getline(std::cin, se);
    estoque = std::stoi(se);

    std::cout << "Fornecedor (ID)..: ";
    std::string sf;
    std::getline(std::cin, sf);
    fornecedor_id = std::stoi(sf);

    std::string sql =
        "INSERT INTO item (nome, marca, preco, estoque, fornecedor_id) VALUES ('"
        + nome + "', '" + marca + "', "
        + std::to_string(preco) + ", "
        + std::to_string(estoque) + ", "
        + std::to_string(fornecedor_id) + ");";

    if (db.executar(sql))
        std::cout << "\nItem cadastrado com sucesso.\n";
}

void Item::listar(Database& db) {

    std::cout << "\n";
    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(25) << "NOME"
              << std::setw(15) << "MARCA"
              << std::setw(10) << "PREÇO"
              << std::setw(10) << "ESTOQUE"
              << "FORN.\n";
    std::cout << std::string(72, '-') << "\n";

    std::string sql = "SELECT id, nome, marca, preco, estoque, fornecedor_id FROM item ORDER BY nome;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db.get(), sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int    iid  = sqlite3_column_int(stmt, 0);
        auto   inome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        auto   imarca= reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        double ipreco= sqlite3_column_double(stmt, 3);
        int    iest  = sqlite3_column_int(stmt, 4);
        int    iforn = sqlite3_column_int(stmt, 5);

        std::cout << std::left
                  << std::setw(5)  << iid
                  << std::setw(25) << (inome  ? inome  : "")
                  << std::setw(15) << (imarca ? imarca : "")
                  << std::setw(10) << std::fixed << std::setprecision(2) << ipreco
                  << std::setw(10) << iest
                  << iforn << "\n";
    }

    sqlite3_finalize(stmt);
}

void Item::alterar(Database& db) {

    listar(db);

    std::cout << "\nID do item a alterar: ";
    std::string sid;
    std::getline(std::cin, sid);
    id = std::stoi(sid);

    std::cout << "Novo nome........: ";
    std::getline(std::cin, nome);

    std::cout << "Nova marca.......: ";
    std::getline(std::cin, marca);

    std::cout << "Novo preço.......: ";
    std::string sp;
    std::getline(std::cin, sp);
    preco = std::stod(sp);

    std::cout << "Novo estoque.....: ";
    std::string se;
    std::getline(std::cin, se);
    estoque = std::stoi(se);

    std::cout << "Novo fornecedor (ID): ";
    std::string sf;
    std::getline(std::cin, sf);
    fornecedor_id = std::stoi(sf);

    std::string sql =
        "UPDATE item SET nome='" + nome +
        "', marca='" + marca +
        "', preco=" + std::to_string(preco) +
        ", estoque=" + std::to_string(estoque) +
        ", fornecedor_id=" + std::to_string(fornecedor_id) +
        " WHERE id=" + std::to_string(id) + ";";

    if (db.executar(sql))
        std::cout << "\nItem alterado com sucesso.\n";
}

void Item::excluir(Database& db) {

    listar(db);

    std::cout << "\nID do item a excluir: ";
    std::string sid;
    std::getline(std::cin, sid);
    id = std::stoi(sid);

    std::string sql = "DELETE FROM item WHERE id=" + std::to_string(id) + ";";

    if (db.executar(sql))
        std::cout << "\nItem excluído com sucesso.\n";
}

bool Item::localizarPorCodigo(Database& db, int codigo) {

    std::string sql = "SELECT id, nome, marca, preco, estoque, fornecedor_id FROM item WHERE id="
                      + std::to_string(codigo) + ";";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db.get(), sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return false;

    bool found = false;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        id           = sqlite3_column_int(stmt, 0);
        nome         = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        marca        = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        preco        = sqlite3_column_double(stmt, 3);
        estoque      = sqlite3_column_int(stmt, 4);
        fornecedor_id= sqlite3_column_int(stmt, 5);
        found = true;
    }

    sqlite3_finalize(stmt);
    return found;
}

bool Item::localizarPorNome(Database& db, const std::string& pesquisa) {

    std::string sql = "SELECT id, nome, marca, preco, estoque, fornecedor_id FROM item WHERE nome LIKE '%"
                      + pesquisa + "%' LIMIT 1;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db.get(), sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return false;

    bool found = false;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        id           = sqlite3_column_int(stmt, 0);
        nome         = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        marca        = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        preco        = sqlite3_column_double(stmt, 3);
        estoque      = sqlite3_column_int(stmt, 4);
        fornecedor_id= sqlite3_column_int(stmt, 5);
        found = true;
    }

    sqlite3_finalize(stmt);
    return found;
}
