#include "AppUI.h"
#include "imgui.h"
#include <cstring>

AppUI::AppUI() {}

const char* GetSpeciesName(AnimalSpecies s) {
    switch (s) {
        case AnimalSpecies::Dog: return "Собака";
        case AnimalSpecies::Cat: return "Кот";
        case AnimalSpecies::Parrot: return "Попугай";
        case AnimalSpecies::Fish: return "Рыбка";
        case AnimalSpecies::GuineaPig: return "Морская свинка";
        default: return "Неизвестно";
    }
}

void AppUI::Render() {
    shop.updateAnimalsState();

    ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(1000, 700), ImGuiCond_FirstUseEver);
    
    ImGui::Begin("Система управления зоомагазином", nullptr, ImGuiWindowFlags_NoCollapse);

    ImGui::TextColored(ImVec4(0.4f, 1.0f, 0.4f, 1.0f), "Касса магазина: %.2f руб.", shop.shopBalance);
    ImGui::Separator();

    if (ImGui::BeginTabBar("MainTabs")) {
        
        if (ImGui::BeginTabItem("Животные")) {
            if (ImGui::Button("Найти на улице")) shop.spawnStreetAnimal();
            ImGui::SameLine();
            if (ImGui::Button("Купить у поставщика")) show_buy_animal = true;
            ImGui::SameLine();
            if (ImGui::Button("Изменить выбранное") && selected_animal != -1) {
                strcpy_s(input_name, shop.animals[selected_animal].name.c_str());
                input_species_idx = (int)shop.animals[selected_animal].species;
                strcpy_s(input_status, shop.animals[selected_animal].currentStatusText.c_str());
                input_animal_price = (float)shop.animals[selected_animal].price;
                show_edit_animal = true;
            }
            
            ImGui::Spacing();

            if (ImGui::BeginTable("table_animals", 6, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
                ImGui::TableSetupColumn("Кличка");
                ImGui::TableSetupColumn("Вид");
                ImGui::TableSetupColumn("Состояние");
                ImGui::TableSetupColumn("Сытость");
                ImGui::TableSetupColumn("Цена");
                ImGui::TableSetupColumn("Статус");
                ImGui::TableHeadersRow();

                for (size_t i = 0; i < shop.animals.size(); i++) {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    bool is_selected = (selected_animal == i);
                    if (ImGui::Selectable(shop.animals[i].name.c_str(), is_selected, ImGuiSelectableFlags_SpanAllColumns)) {
                        selected_animal = i;
                    }
                    ImGui::TableSetColumnIndex(1); ImGui::Text("%s", GetSpeciesName(shop.animals[i].species));
                    ImGui::TableSetColumnIndex(2); ImGui::Text("%s", shop.animals[i].currentStatusText.c_str());
                    ImGui::TableSetColumnIndex(3);
                    if (shop.animals[i].satiety < 20) ImGui::TextColored(ImVec4(1, 0, 0, 1), "%d%%", shop.animals[i].satiety);
                    else ImGui::Text("%d%%", shop.animals[i].satiety);
                    
                    ImGui::TableSetColumnIndex(4); ImGui::Text("%.2f", shop.animals[i].price);
                    ImGui::TableSetColumnIndex(5);
                    if (!shop.animals[i].isAlive()) ImGui::TextColored(ImVec4(1, 0, 0, 1), "МЕРТВ");
                    else if (shop.animals[i].isSold()) ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1), "ПРОДАН");
                    else if (shop.animals[i].status == AnimalStatus::Sick) ImGui::TextColored(ImVec4(1, 0.5f, 0, 1), "БОЛЕН");
                    else ImGui::Text("В магазине");
                }
                ImGui::EndTable();
            }

            if (selected_animal != -1) {
                ImGui::Spacing();
                ImGui::Separator();
                ImGui::Text("Управление: %s", shop.animals[selected_animal].name.c_str());
                
                if (!shop.animals[selected_animal].isAlive()) {
                    ImGui::TextColored(ImVec4(1, 0, 0, 1), "Это животное мертво.");
                    if (ImGui::Button("Удалить из списка")) {
                        shop.animals.erase(shop.animals.begin() + selected_animal);
                        selected_animal = -1;
                        ImGui::EndTabItem();
                        ImGui::EndTabBar();
                        ImGui::End();
                        return;
                    }
                } else if (shop.animals[selected_animal].isSold()) {
                    ImGui::TextColored(ImVec4(1, 1, 0, 1), "Животное продано.");
                } else {
                    ImGui::Text("Сытость: %d%%", shop.animals[selected_animal].satiety);
                    ImGui::SameLine();
                    if (ImGui::Button("Покормить")) shop.feedAnimal(shop.animals[selected_animal].id);
                    ImGui::SameLine();
                    if (ImGui::Button("Поиграть")) shop.playWithAnimal(shop.animals[selected_animal].id);
                    ImGui::SameLine();
                    if (ImGui::Button("Вакцинировать")) shop.vaccinateAnimal(shop.animals[selected_animal].id);
                    
                    if (shop.animals[selected_animal].status == AnimalStatus::Sick) {
                        ImGui::SameLine();
                        if (ImGui::Button("Лечить")) shop.cureAnimal(shop.animals[selected_animal].id);
                    }
                }

                if (ImGui::BeginTable("table_history", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
                    ImGui::TableSetupColumn("Дата");
                    ImGui::TableSetupColumn("Событие");
                    ImGui::TableHeadersRow();
                    for (const auto& rec : shop.animals[selected_animal].history) {
                        ImGui::TableNextRow();
                        ImGui::TableSetColumnIndex(0); ImGui::Text("%s", rec.date.c_str());
                        ImGui::TableSetColumnIndex(1); ImGui::Text("%s", rec.status.c_str());
                    }
                    ImGui::EndTable();
                }
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Товары")) {
            if (ImGui::Button("Добавить товар")) show_add_product = true;
            ImGui::Spacing();
            
            if (ImGui::BeginTable("table_products", 5, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
                ImGui::TableSetupColumn("Название");
                ImGui::TableSetupColumn("Для кого");
                ImGui::TableSetupColumn("Остаток");
                ImGui::TableSetupColumn("Цены");
                ImGui::TableSetupColumn("Действие");
                ImGui::TableHeadersRow();

                for (int cat = 0; cat < 3; cat++) {
                    ProductCategory category = static_cast<ProductCategory>(cat);
                    const char* cat_name = (cat == 0) ? "КОРМА" : (cat == 1) ? "ИГРУШКИ" : "МЕДИКАМЕНТЫ";
                    
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.2f, 1.0f), "--- %s ---", cat_name);

                    for (const auto& p : shop.products) {
                        if (p.category == category) {
                            ImGui::TableNextRow();
                            ImGui::TableSetColumnIndex(0); ImGui::Text("%s", p.name.c_str());
                            ImGui::TableSetColumnIndex(1); ImGui::Text("%s", GetSpeciesName(p.targetSpecies));
                            ImGui::TableSetColumnIndex(2); ImGui::Text("%d", p.stock);
                            ImGui::TableSetColumnIndex(3); ImGui::Text("%.2f / %.2f", p.purchasePrice, p.price);
                            ImGui::TableSetColumnIndex(4);
                        }
                    }
                }
                ImGui::EndTable();
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Заказы")) {
            if (ImGui::Button("Новый заказ")) {
                current_cart.clear();
                current_cart_total = 0.0;
                show_add_order = true;
            }
            ImGui::Spacing();
            if (ImGui::BeginTable("table_orders", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
                ImGui::TableSetupColumn("ID");
                ImGui::TableSetupColumn("Покупатель");
                ImGui::TableSetupColumn("Сумма");
                ImGui::TableSetupColumn("Статус");
                ImGui::TableHeadersRow();
                for (const auto& o : shop.orders) {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0); ImGui::Text("%d", o.orderId);
                    ImGui::TableSetColumnIndex(1);
                    std::string cust_name = "Неизвестно";
                    for (const auto& c : shop.customers) if (c.id == o.customerId) cust_name = c.fullName;
                    ImGui::Text("%s", cust_name.c_str());
                    ImGui::TableSetColumnIndex(2); ImGui::Text("%.2f руб.", o.totalAmount);
                    ImGui::TableSetColumnIndex(3); ImGui::Text("%s", o.status.c_str());
                }
                ImGui::EndTable();
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Поставщики")) {
            if (ImGui::Button("Добавить поставщика")) show_add_supplier = true;
            ImGui::SameLine();
            if (ImGui::Button("Закупить товар")) show_buy_stock = true;
            
            ImGui::Spacing();
            if (ImGui::BeginTable("table_suppliers", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
                ImGui::TableSetupColumn("ID");
                ImGui::TableSetupColumn("Название");
                ImGui::TableSetupColumn("Контакты");
                ImGui::TableHeadersRow();
                for (const auto& s : shop.suppliers) {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0); ImGui::Text("%d", s.id);
                    ImGui::TableSetColumnIndex(1); ImGui::Text("%s", s.name.c_str());
                    ImGui::TableSetColumnIndex(2); ImGui::Text("%s", s.contactInfo.c_str());
                }
                ImGui::EndTable();
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Покупатели")) {
            if (ImGui::Button("Добавить покупателя")) show_add_customer = true;
            ImGui::Spacing();
            if (ImGui::BeginTable("table_customers", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
                ImGui::TableSetupColumn("ID");
                ImGui::TableSetupColumn("ФИО");
                ImGui::TableSetupColumn("Телефон");
                ImGui::TableHeadersRow();
                for (const auto& c : shop.customers) {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0); ImGui::Text("%d", c.id);
                    ImGui::TableSetColumnIndex(1); ImGui::Text("%s", c.fullName.c_str());
                    ImGui::TableSetColumnIndex(2); ImGui::Text("%s", c.phone.c_str());
                }
                ImGui::EndTable();
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Журнал операций")) {
            if (ImGui::Button("Очистить журнал")) shop.logger.logs.clear();
            ImGui::Spacing();
            for (const auto& log : shop.logger.logs) ImGui::Text("- %s", log.c_str());
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
    ImGui::End();

    if (show_buy_animal) ImGui::OpenPopup("Купить животное");
    if (ImGui::BeginPopupModal("Купить животное", &show_buy_animal, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::PushItemWidth(300);
        if (ImGui::BeginCombo("Поставщик", shop.suppliers.empty() ? "Нет" : shop.suppliers[input_buy_animal_sup_idx].name.c_str())) {
            for (int i = 0; i < shop.suppliers.size(); i++) if (ImGui::Selectable(shop.suppliers[i].name.c_str(), input_buy_animal_sup_idx == i)) input_buy_animal_sup_idx = i;
            ImGui::EndCombo();
        }
        
        const char* species_names[] = { "Собака", "Кот", "Попугай", "Рыбка", "Морская свинка" };
        if (ImGui::BeginCombo("Вид", species_names[input_buy_animal_species_idx])) {
            for (int i = 0; i < 5; i++) if (ImGui::Selectable(species_names[i], input_buy_animal_species_idx == i)) input_buy_animal_species_idx = i;
            ImGui::EndCombo();
        }
        
        ImGui::InputText("Кличка", input_buy_animal_name, IM_ARRAYSIZE(input_buy_animal_name));
        ImGui::InputFloat("Цена продажи", &input_buy_animal_price);
        ImGui::PopItemWidth();
        
        if (!shop.suppliers.empty()) {
            ImGui::Text("Закупочная цена: %.2f руб.", input_buy_animal_price * 0.7);
        }
        
        ImGui::Separator();
        if (ImGui::Button("Купить")) {
            if (!shop.suppliers.empty()) {
                if (shop.isAnimalNameTaken(input_buy_animal_name)) {
                    shop.logger.addLog("Ошибка: Животное с кличкой " + std::string(input_buy_animal_name) + " уже существует!");
                } else {
                    AnimalSpecies sp = static_cast<AnimalSpecies>(input_buy_animal_species_idx);
                    if (shop.buyAnimal(shop.suppliers[input_buy_animal_sup_idx].id, sp, input_buy_animal_name, input_buy_animal_price)) {
                        input_buy_animal_name[0] = '\0';
                        input_buy_animal_price = 0.0f;
                        show_buy_animal = false; ImGui::CloseCurrentPopup();
                    }
                }
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) { show_buy_animal = false; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }

    if (show_edit_animal) ImGui::OpenPopup("Редактировать животное");
    if (ImGui::BeginPopupModal("Редактировать животное", &show_edit_animal, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::PushItemWidth(300);
        ImGui::InputText("Кличка", input_name, IM_ARRAYSIZE(input_name));
        
        const char* species_names[] = { "Собака", "Кот", "Попугай", "Рыбка", "Морская свинка" };
        if (ImGui::BeginCombo("Вид", species_names[input_species_idx])) {
            for (int i = 0; i < 5; i++) if (ImGui::Selectable(species_names[i], input_species_idx == i)) input_species_idx = i;
            ImGui::EndCombo();
        }

        ImGui::InputFloat("Цена", &input_animal_price);
        ImGui::PopItemWidth();
        
        if (ImGui::Button("Сохранить")) {
            shop.animals[selected_animal].name = input_name;
            shop.animals[selected_animal].species = static_cast<AnimalSpecies>(input_species_idx);
            shop.animals[selected_animal].price = input_animal_price;
            shop.logger.addLog("Изменены данные животного: " + std::string(input_name));
            show_edit_animal = false; ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) { show_edit_animal = false; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }

    if (show_add_product) ImGui::OpenPopup("Добавить товар");
    if (ImGui::BeginPopupModal("Добавить товар", &show_add_product, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::PushItemWidth(300);
        ImGui::InputText("Название", input_product_name, IM_ARRAYSIZE(input_product_name));
        
        const char* cat_names[] = { "Корм", "Игрушка", "Лекарство" };
        if (ImGui::BeginCombo("Категория", cat_names[input_product_cat_idx])) {
            for (int i = 0; i < 3; i++) if (ImGui::Selectable(cat_names[i], input_product_cat_idx == i)) input_product_cat_idx = i;
            ImGui::EndCombo();
        }

        const char* species_names[] = { "Собака", "Кот", "Попугай", "Рыбка", "Морская свинка" };
        if (ImGui::BeginCombo("Для кого", species_names[input_product_species_idx])) {
            for (int i = 0; i < 5; i++) if (ImGui::Selectable(species_names[i], input_product_species_idx == i)) input_product_species_idx = i;
            ImGui::EndCombo();
        }

        ImGui::InputInt("Количество", &input_product_stock);
        ImGui::InputFloat("Цена закупки", &input_product_purchase_price);
        ImGui::InputFloat("Цена продажи", &input_product_price);
        ImGui::PopItemWidth();
        
        if (ImGui::Button("Создать")) {
            if (shop.isProductNameTaken(input_product_name)) {
                shop.logger.addLog("Ошибка: Товар " + std::string(input_product_name) + " уже существует!");
            } else {
                ProductCategory cat = static_cast<ProductCategory>(input_product_cat_idx);
                AnimalSpecies target = static_cast<AnimalSpecies>(input_product_species_idx);
                shop.products.push_back(Product(shop.nextProductId++, input_product_name, cat, target, input_product_stock, input_product_purchase_price, input_product_price));
                shop.logger.addLog("Добавлен товар: " + std::string(input_product_name));
                input_product_name[0] = '\0'; input_product_stock = 0; input_product_purchase_price = 0.0f; input_product_price = 0.0f;
                show_add_product = false; ImGui::CloseCurrentPopup();
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) { show_add_product = false; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }

    if (show_add_order) ImGui::OpenPopup("Новый заказ");
    if (ImGui::BeginPopupModal("Новый заказ", &show_add_order, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::PushItemWidth(300);
        if (ImGui::BeginCombo("Покупатель", shop.customers.empty() ? "Нет" : shop.customers[input_customer_idx].fullName.c_str())) {
            for (int i = 0; i < shop.customers.size(); i++) if (ImGui::Selectable(shop.customers[i].fullName.c_str(), input_customer_idx == i)) input_customer_idx = i;
            ImGui::EndCombo();
        }
        
        ImGui::Separator();
        ImGui::Text("Добавление в чек:");
        
        if (ImGui::BeginCombo("Товар", shop.products.empty() ? "Нет" : shop.products[input_order_product_idx].name.c_str())) {
            for (int i = 0; i < shop.products.size(); i++) if (ImGui::Selectable(shop.products[i].name.c_str(), input_order_product_idx == i)) input_order_product_idx = i;
            ImGui::EndCombo();
        }
        
        ImGui::InputInt("Количество товара", &input_order_qty);
        if (input_order_qty < 1) input_order_qty = 1;
        
        if (ImGui::Button("Добавить товар в чек")) {
            if (!shop.products.empty()) {
                auto& p = shop.products[input_order_product_idx];
                current_cart.push_back({p.id, input_order_qty, p.price, false});
                current_cart_total += (p.price * input_order_qty);
            }
        }

        ImGui::Separator();
        
        std::vector<int> available_animals;
        for (int i = 0; i < shop.animals.size(); i++) {
            if (shop.animals[i].isAlive() && !shop.animals[i].isSold() && shop.animals[i].status != AnimalStatus::Sick && shop.animals[i].satiety >= 30) available_animals.push_back(i);
        }
        
        if (!available_animals.empty()) {
            std::string animal_preview = shop.animals[available_animals[input_order_animal_idx]].name;
            if (ImGui::BeginCombo("Животное", animal_preview.c_str())) {
                for (int i = 0; i < available_animals.size(); i++) {
                    if (ImGui::Selectable(shop.animals[available_animals[i]].name.c_str(), input_order_animal_idx == i)) input_order_animal_idx = i;
                }
                ImGui::EndCombo();
            }
            if (ImGui::Button("Добавить животное в чек")) {
                int real_idx = available_animals[input_order_animal_idx];
                auto& a = shop.animals[real_idx];
                current_cart.push_back({a.id, 1, a.price, true});
                current_cart_total += a.price;
            }
        } else {
            ImGui::Text("Нет здоровых и сытых животных для продажи.");
        }
        
        ImGui::PopItemWidth();
        ImGui::Separator();
        
        ImGui::Text("Текущий чек:");
        for (const auto& item : current_cart) {
            if (item.is_animal) {
                std::string aname = "";
                for (const auto& a : shop.animals) if (a.id == item.prodId) aname = a.name;
                ImGui::Text("- Животное: %s = %.2f руб.", aname.c_str(), item.price);
            } else {
                std::string pname = "";
                for (const auto& p : shop.products) if (p.id == item.prodId) pname = p.name;
                ImGui::Text("- %s x%d = %.2f руб.", pname.c_str(), item.qty, item.price * item.qty);
            }
        }
        ImGui::TextColored(ImVec4(1, 1, 0, 1), "Итого: %.2f руб.", current_cart_total);
        
        ImGui::Separator();
        
        if (ImGui::Button("Оформить заказ")) {
            if (!current_cart.empty()) {
                shop.createOrder(input_customer_idx + 1);
                auto& newOrder = shop.orders.back();
                bool success = true;
                for (const auto& item : current_cart) {
                    if (item.is_animal) {
                        if (!shop.sellAnimal(item.prodId, input_customer_idx + 1)) success = false;
                        else newOrder.addItem(item.prodId, 1, item.price, true);
                    } else {
                        if (shop.sellItem(item.prodId, item.qty)) newOrder.addItem(item.prodId, item.qty, item.price, false);
                        else success = false;
                    }
                }
                if (success) shop.logger.addLog("Заказ #" + std::to_string(newOrder.orderId) + " оформлен на сумму " + std::to_string((int)newOrder.totalAmount) + " руб.");
                current_cart.clear(); current_cart_total = 0.0;
                show_add_order = false; ImGui::CloseCurrentPopup();
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) { current_cart.clear(); current_cart_total = 0.0; show_add_order = false; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }

    if (show_buy_stock) ImGui::OpenPopup("Закупка товара");
    if (ImGui::BeginPopupModal("Закупка товара", &show_buy_stock, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::PushItemWidth(300);
        if (ImGui::BeginCombo("Товар", shop.products.empty() ? "Нет" : shop.products[input_buy_product_idx].name.c_str())) {
            for (int i = 0; i < shop.products.size(); i++) if (ImGui::Selectable(shop.products[i].name.c_str(), input_buy_product_idx == i)) input_buy_product_idx = i;
            ImGui::EndCombo();
        }
        if (ImGui::BeginCombo("Поставщик", shop.suppliers.empty() ? "Нет" : shop.suppliers[input_buy_supplier_idx].name.c_str())) {
            for (int i = 0; i < shop.suppliers.size(); i++) if (ImGui::Selectable(shop.suppliers[i].name.c_str(), input_buy_supplier_idx == i)) input_buy_supplier_idx = i;
            ImGui::EndCombo();
        }
        ImGui::InputInt("Количество", &input_buy_qty);
        if (input_buy_qty < 1) input_buy_qty = 1;
        ImGui::PopItemWidth();

        if (!shop.products.empty()) ImGui::Text("Стоимость закупки: %.2f руб.", shop.products[input_buy_product_idx].purchasePrice * input_buy_qty);
        ImGui::Separator();

        if (ImGui::Button("Закупить")) {
            if (!shop.products.empty() && !shop.suppliers.empty()) {
                if (shop.buyStock(shop.products[input_buy_product_idx].id, shop.suppliers[input_buy_supplier_idx].id, input_buy_qty)) {
                    show_buy_stock = false; ImGui::CloseCurrentPopup();
                }
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) { show_buy_stock = false; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }

    if (show_add_customer) ImGui::OpenPopup("Добавить покупателя");
    if (ImGui::BeginPopupModal("Добавить покупателя", &show_add_customer, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::PushItemWidth(300);
        ImGui::InputText("ФИО", input_cust_name, IM_ARRAYSIZE(input_cust_name));
        ImGui::InputText("Телефон", input_cust_phone, IM_ARRAYSIZE(input_cust_phone));
        ImGui::PopItemWidth();
        if (ImGui::Button("Создать")) {
            shop.customers.push_back(Customer(shop.nextCustomerId++, input_cust_name, input_cust_phone));
            shop.logger.addLog("Добавлен покупатель: " + std::string(input_cust_name));
            input_cust_name[0] = '\0'; input_cust_phone[0] = '\0';
            show_add_customer = false; ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) { show_add_customer = false; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }

    if (show_add_supplier) ImGui::OpenPopup("Добавить поставщика");
    if (ImGui::BeginPopupModal("Добавить поставщика", &show_add_supplier, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::PushItemWidth(300);
        ImGui::InputText("Название", input_sup_name, IM_ARRAYSIZE(input_sup_name));
        ImGui::InputText("Контакты", input_sup_contact, IM_ARRAYSIZE(input_sup_contact));
        ImGui::PopItemWidth();
        if (ImGui::Button("Создать")) {
            if (shop.isSupplierNameTaken(input_sup_name)) {
                shop.logger.addLog("Ошибка: Поставщик " + std::string(input_sup_name) + " уже существует!");
            } else {
                shop.suppliers.push_back(Supplier(shop.nextSupplierId++, input_sup_name, input_sup_contact));
                shop.logger.addLog("Добавлен поставщик: " + std::string(input_sup_name));
                input_sup_name[0] = '\0'; input_sup_contact[0] = '\0';
                show_add_supplier = false; ImGui::CloseCurrentPopup();
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) { show_add_supplier = false; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }
}