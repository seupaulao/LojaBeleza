#include "Fornecedor.h"
#include <iostream>
#include <iomanip>
#include <string>
#include "sqlite3.h"

void Fornecedor::inserir(Database& db) {

    std::cout << "\nNome.............: ";
    std::getline(std::cin, nome);

    std::cout << "Telefone.........: ";
    std::getline(std::cin, telefone);

    std::cout << "E-mail...........: ";
    std::getline(std::cin, email);

    std::string sql =
        "INSERT INTO fornecedor (nome, telefone, email) VALUES ('"
        + nome + "', '" + telefone + "', '" + email + "');";

    if (db.executar(sql))
        std::cout << "\nFornecedor cadastrado com sucesso.\n";
}

void Fornecedor::listar(Database& db) {

    std::cout << "\n";
    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(30) << "NOME"
              << std::setw(18) << "TELEFONE"
              << "E-MAIL\n";
    std::cout << std::string(75, '-') << "\n";

    std::string sql = "SELECT id, nome, telefone, email FROM fornecedor ORDER BY nome;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db.get(), sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int   fid  = sqlite3_column_int(stmt, 0);
        auto  fnome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        auto  ftel  = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        auto  femail= reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

        std::cout << std::left
                  << std::setw(5)  << fid
                  << std::setw(30) << (fnome  ? fnome  : "")
                  << std::setw(18) << (ftel   ? ftel   : "")
                  << (femail ? femail : "") << "\n";
    }

    sqlite3_finalize(stmt);
}

void Fornecedor::alterar(Database& db) {

    listar(db);

    std::cout << "\nID do fornecedor a alterar: ";
    std::string sid;
    std::getline(std::cin, sid);
    id = std::stoi(sid);

    std::cout << "Novo nome........: ";
    std::getline(std::cin, nome);

    std::cout << "Novo telefone....: ";
    std::getline(std::cin, telefone);

    std::cout << "Novo e-mail......: ";
    std::getline(std::cin, email);

    std::string sql =
        "UPDATE fornecedor SET nome='" + nome +
        "', telefone='" + telefone +
        "', email='" + email +
        "' WHERE id=" + std::to_string(id) + ";";

    if (db.executar(sql))
        std::cout << "\nFornecedor alterado com sucesso.\n";
}

void Fornecedor::excluir(Database& db) {

    listar(db);

    std::cout << "\nID do fornecedor a excluir: ";
    std::string sid;
    std::getline(std::cin, sid);
    id = std::stoi(sid);

    std::string sql = "DELETE FROM fornecedor WHERE id=" + std::to_string(id) + ";";

    if (db.executar(sql))
        std::cout << "\nFornecedor excluído com sucesso.\n";
}
