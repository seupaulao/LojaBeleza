#include "Database.h"
#include <iostream>

bool Database::conectar(const std::string& caminho) {

    int rc = sqlite3_open(caminho.c_str(), &db);

    if (rc != SQLITE_OK) {
        std::cerr << "Erro ao abrir banco: " << sqlite3_errmsg(db) << "\n";
        return false;
    }

    // Ativa suporte a chaves estrangeiras
    executar("PRAGMA foreign_keys = ON;");

    // Cria tabelas se ainda não existirem
    std::string schema =
        "CREATE TABLE IF NOT EXISTS fornecedor("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  nome TEXT NOT NULL,"
        "  telefone TEXT,"
        "  email TEXT"
        ");"

        "CREATE TABLE IF NOT EXISTS cliente("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  nome TEXT NOT NULL,"
        "  telefone TEXT"
        ");"

        "CREATE TABLE IF NOT EXISTS item("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  nome TEXT NOT NULL,"
        "  marca TEXT,"
        "  preco REAL,"
        "  estoque INTEGER,"
        "  fornecedor_id INTEGER,"
        "  FOREIGN KEY(fornecedor_id) REFERENCES fornecedor(id)"
        ");"

        "CREATE TABLE IF NOT EXISTS venda("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  data TEXT,"
        "  cliente_id INTEGER,"
        "  total REAL,"
        "  recebido REAL,"
        "  troco REAL,"
        "  FOREIGN KEY(cliente_id) REFERENCES cliente(id)"
        ");"

        "CREATE TABLE IF NOT EXISTS venda_item("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  venda_id INTEGER,"
        "  item_id INTEGER,"
        "  quantidade INTEGER,"
        "  preco REAL,"
        "  subtotal REAL,"
        "  FOREIGN KEY(venda_id) REFERENCES venda(id),"
        "  FOREIGN KEY(item_id) REFERENCES item(id)"
        ");";

    return executar(schema);
}

void Database::fechar() {

    if (db) {
        sqlite3_close(db);
        db = nullptr;
    }
}

bool Database::executar(const std::string& sql) {

    char* erro = nullptr;

    int rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &erro);

    if (rc != SQLITE_OK) {
        std::cerr << "Erro SQL: " << erro << "\n";
        sqlite3_free(erro);
        return false;
    }

    return true;
}

sqlite3* Database::get() {

    return db;
}
