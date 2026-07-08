#include <iostream>
#include "Database.h"
#include "Menu.h"

int main() {

    Database db;

    if (!db.conectar("loja.db")) {
        std::cerr << "Não foi possível abrir o banco de dados.\n";
        return 1;
    }

    Menu menu;
    menu.principal(db);

    db.fechar();

    return 0;
}
