#pragma once

#include <string>
#include "sqlite3.h"

class Database {

private:

    sqlite3* db = nullptr;

public:

    bool conectar(const std::string& caminho = "loja.db");

    void fechar();

    bool executar(const std::string& sql);

    sqlite3* get();

};
