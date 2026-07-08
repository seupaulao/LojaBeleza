#pragma once

#include <string>
#include "Database.h"

class Fornecedor {

public:

    int id = 0;
    std::string nome;
    std::string telefone;
    std::string email;

    void inserir(Database& db);

    void listar(Database& db);

    void alterar(Database& db);

    void excluir(Database& db);

};
