#pragma once

#include "Database.h"

class Menu {

public:

    void principal(Database& db);

private:

    void menuFornecedor(Database& db);

    void menuCliente(Database& db);

    void menuItem(Database& db);

    void menuCaixa(Database& db);

};
