#include "Cliente.h"
#include <iostream>
#include <iomanip>
#include "sqlite3.h"

void Cliente::inserir(Database& db) {

    std::cout << "\nNome.............: ";
    std::getline(std::cin, nome);

    std::cout << "Telefone.........: ";
    std::getline(std::cin, telefone);

    std::string sql =
        "INSERT INTO cliente (nome, telefone) VALUES ('"
        + nome + "', '" + telefone + "');";

    if (db.executar(sql))
        std::cout << "\nCliente cadastrado com sucesso.\n";
}

void Cliente::listar(Database& db) {

    std::cout << "\n";
    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(30) << "NOME"
              << "TELEFONE\n";
    std::cout << std::string(55, '-') << "\n";

    std::string sql = "SELECT id, nome, telefone FROM cliente ORDER BY nome;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db.get(), sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int  cid  = sqlite3_column_int(stmt, 0);
        auto cnome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        auto ctel  = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));

        std::cout << std::left
                  << std::setw(5)  << cid
                  << std::setw(30) << (cnome ? cnome : "")
                  << (ctel ? ctel : "") << "\n";
    }

    sqlite3_finalize(stmt);
}

void Cliente::alterar(Database& db) {

    listar(db);

    std::cout << "\nID do cliente a alterar: ";
    std::string sid;
    std::getline(std::cin, sid);
    id = std::stoi(sid);

    std::cout << "Novo nome........: ";
    std::getline(std::cin, nome);

    std::cout << "Novo telefone....: ";
    std::getline(std::cin, telefone);

    std::string sql =
        "UPDATE cliente SET nome='" + nome +
        "', telefone='" + telefone +
        "' WHERE id=" + std::to_string(id) + ";";

    if (db.executar(sql))
        std::cout << "\nCliente alterado com sucesso.\n";
}

void Cliente::excluir(Database& db) {

    listar(db);

    std::cout << "\nID do cliente a excluir: ";
    std::string sid;
    std::getline(std::cin, sid);
    id = std::stoi(sid);

    std::string sql = "DELETE FROM cliente WHERE id=" + std::to_string(id) + ";";

    if (db.executar(sql))
        std::cout << "\nCliente excluído com sucesso.\n";
}
