#include "AppUI.h"
#include "imgui.h"
#include <cstring>
#include <cctype>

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

const char* GetBreedName(AnimalBreed b) {
    switch (b) {
        case AnimalBreed::Dog_Labrador: return "Лабрадор";
        case AnimalBreed::Dog_Husky: return "Хаски";
        case AnimalBreed::Dog_Mestizo: return "Метис";
        case AnimalBreed::Cat_British: return "Британская";
        case AnimalBreed::Cat_Sphinx: return "Сфинкс";
        case AnimalBreed::Cat_Mestizo: return "Метис";
        case AnimalBreed::Fish_Guppy: return "Гуппи";
        case AnimalBreed::Fish_Goldfish: return "Золотая рыбка";
        case AnimalBreed::Fish_Angelfish: return "Скалярия";
        case AnimalBreed::Parrot_Macaw: return "Ара";
        case AnimalBreed::Parrot_Cockatiel: return "Корелла";
        case AnimalBreed::Parrot_Budgie: return "Волнистый";
        case AnimalBreed::GuineaPig_American: return "Американская";
        case AnimalBreed::GuineaPig_Peruvian: return "Перуанская";
        case AnimalBreed::GuineaPig_Rex: return "Рекс";
        default: return "Обычный";
    }
}

void GetBreedsForSpecies(AnimalSpecies s, std::vector<AnimalBreed>& breeds, std::vector<const char*>& names) {
    breeds.clear(); names.clear();
    if (s == AnimalSpecies::Dog) {
        breeds = { AnimalBreed::Dog_Labrador, AnimalBreed::Dog_Husky, AnimalBreed::Dog_Mestizo };
        names = { "Лабрадор", "Хаски", "Метис" };
    } else if (s == AnimalSpecies::Cat) {
        breeds = { AnimalBreed::Cat_British, AnimalBreed::Cat_Sphinx, AnimalBreed::Cat_Mestizo };
        names = { "Британская", "Сфинкс", "Метис" };
    } else if (s == AnimalSpecies::Fish) {
        breeds = { AnimalBreed::Fish_Guppy, AnimalBreed::Fish_Goldfish, AnimalBreed::Fish_Angelfish };
        names = { "Гуппи", "Золотая", "Скалярия" };
    } else if (s == AnimalSpecies::Parrot) {
        breeds = { AnimalBreed::Parrot_Macaw, AnimalBreed::Parrot_Cockatiel, AnimalBreed::Parrot_Budgie };
        names = { "Ара", "Корелла", "Волнистый" };
    } else if (s == AnimalSpecies::GuineaPig) {
        breeds = { AnimalBreed::GuineaPig_American, AnimalBreed::GuineaPig_Peruvian, AnimalBreed::GuineaPig_Rex };
        names = { "Американская", "Перуанская", "Рекс" };
    } else {
        breeds = { AnimalBreed::None };
        names = { "Обычный" };
    }
}

bool MatchesFilter(const char* text, const char* filter) {
    if (filter[0] == '\0') return true;
    std::string s1(text), s2(filter);
    for (auto& c : s1) c = tolower(c);
    for (auto& c : s2) c = tolower(c);
    return s1.find(s2) != std::string::npos;
}

void AppUI::Render() {
    shop.updateAnimalsState();

    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    
    ImGui::Begin("MainWindow", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus);
    
    ImGui::PopStyleVar(3);

    ImGui::SetCursorPos(ImVec2(10, 10));
    ImGui::TextColored(ImVec4(0.4f, 1.0f, 0.4f, 1.0f), "Касса магазина: %.2f руб.", shop.shopBalance);
    ImGui::Separator();

    ImGui::SetCursorPos(ImVec2(10, 40));
    ImGui::BeginChild("MainContent", ImVec2(0, 0), false);

    if (ImGui::BeginTabBar("MainTabs")) {
        
        if (ImGui::BeginTabItem("Животные")) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.6f, 0.2f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.7f, 0.3f, 1.0f));
            if (ImGui::Button("Найти на улице")) shop.spawnStreetAnimal();
            ImGui::SameLine();
            if (ImGui::Button("Купить у поставщика")) show_buy_animal = true;
            ImGui::PopStyleColor(2);

            ImGui::SameLine();
            ImGui::SetNextItemWidth(250);
            ImGui::InputText("Фильтр (кличка/порода)", filter_animal, IM_ARRAYSIZE(filter_animal));
            
            float availWidth = ImGui::GetContentRegionAvail().x;
            float leftWidth = availWidth * 0.7f;
            float rightWidth = availWidth * 0.3f - 8.0f;

            ImGui::BeginChild("LeftPanel", ImVec2(leftWidth, 0), true);
            if (ImGui::BeginTable("table_animals", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable)) {
                ImGui::TableSetupColumn("Кличка");
                ImGui::TableSetupColumn("Вид");
                ImGui::TableSetupColumn("Порода");
                ImGui::TableSetupColumn("Место содержания");
                ImGui::TableSetupColumn("Сытость");
                ImGui::TableSetupColumn("Цена");
                ImGui::TableSetupColumn("Статус");
                ImGui::TableHeadersRow();

                for (size_t i = 0; i < shop.animals.size(); i++) {
                    if (!MatchesFilter(shop.animals[i].name.c_str(), filter_animal) && !MatchesFilter(GetBreedName(shop.animals[i].breed), filter_animal)) continue;

                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    bool is_selected = (selected_animal == i);
                    if (ImGui::Selectable(shop.animals[i].name.c_str(), is_selected, ImGuiSelectableFlags_SpanAllColumns)) {
                        selected_animal = i;
                    }
                    ImGui::TableSetColumnIndex(1); ImGui::Text("%s", GetSpeciesName(shop.animals[i].species));
                    ImGui::TableSetColumnIndex(2); ImGui::Text("%s", GetBreedName(shop.animals[i].breed));
                    ImGui::TableSetColumnIndex(3); ImGui::Text("%s %d", shop.getCageTypeName(shop.animals[i].species).c_str(), shop.animals[i].cageId);
                    ImGui::TableSetColumnIndex(4);
                    if (shop.animals[i].satiety < 20) ImGui::TextColored(ImVec4(1, 0, 0, 1), "%d%%", shop.animals[i].satiety);
                    else ImGui::Text("%d%%", shop.animals[i].satiety);
                    
                    ImGui::TableSetColumnIndex(5); ImGui::Text("%.2f", shop.animals[i].price);
                    ImGui::TableSetColumnIndex(6);
                    if (!shop.animals[i].isAlive()) ImGui::TextColored(ImVec4(1, 0, 0, 1), "МЕРТВ");
                    else if (shop.animals[i].isSold()) ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1), "ПРОДАН");
                    else if (shop.animals[i].status == AnimalStatus::Sick) ImGui::TextColored(ImVec4(1, 0.5f, 0, 1), "БОЛЕН");
                    else ImGui::Text("В магазине");
                }
                ImGui::EndTable();
            }
            ImGui::EndChild();

            ImGui::SameLine();
            ImGui::BeginChild("RightPanel", ImVec2(rightWidth, 0), true);
            if (selected_animal != -1 && selected_animal < shop.animals.size()) {
                ImGui::TextColored(ImVec4(0.8f, 0.8f, 1.0f, 1.0f), "Редактирование:");
                ImGui::Separator();
                
                char name_buf[128];
                strcpy_s(name_buf, shop.animals[selected_animal].name.c_str());
                if (ImGui::InputText("Кличка", name_buf, IM_ARRAYSIZE(name_buf), ImGuiInputTextFlags_EnterReturnsTrue)) {
                    if (shop.isAnimalNameTaken(name_buf)) {
                        shop.logger.addLog("Ошибка: Кличка " + std::string(name_buf) + " уже занята!");
                    } else {
                        shop.animals[selected_animal].name = name_buf;
                        shop.animals[selected_animal].addStatus("Сегодня", shop.logger.getTimeString(), "Изменена кличка на " + std::string(name_buf));
                        shop.logger.addLog("Изменена кличка животного ID " + std::to_string(shop.animals[selected_animal].id) + " на " + std::string(name_buf));
                    }
                }
                
                float price_f = (float)shop.animals[selected_animal].price;
                if (ImGui::InputFloat("Цена", &price_f, 0, 0, "%.2f", ImGuiInputTextFlags_EnterReturnsTrue)) {
                    shop.animals[selected_animal].price = price_f;
                    shop.animals[selected_animal].addStatus("Сегодня", shop.logger.getTimeString(), "Изменена цена на " + std::to_string((int)price_f));
                    shop.logger.addLog("Изменена цена животного ID " + std::to_string(shop.animals[selected_animal].id) + " на " + std::to_string((int)price_f));
                }

                if (shop.animals[selected_animal].isAlive() && !shop.animals[selected_animal].isSold()) {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.6f, 0.2f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.7f, 0.3f, 1.0f));
                    if (ImGui::Button("Продать выбранное", ImVec2(-1, 30))) {
                        show_sell_animal = true;
                    }
                    ImGui::PopStyleColor(2);
                    ImGui::Spacing();

                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.7f, 0.5f, 0.2f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.8f, 0.6f, 0.3f, 1.0f));
                    if (ImGui::Button("Покормить")) shop.feedAnimal(shop.animals[selected_animal].id);
                    if (ImGui::Button("Поиграть")) shop.playWithAnimal(shop.animals[selected_animal].id);
                    
                    if (shop.animals[selected_animal].species != AnimalSpecies::Fish) {
                        if (ImGui::Button("Вакцинировать")) shop.vaccinateAnimal(shop.animals[selected_animal].id);
                    }
                    
                    if (shop.animals[selected_animal].status == AnimalStatus::Sick) {
                        if (ImGui::Button("Лечить")) shop.cureAnimal(shop.animals[selected_animal].id);
                    }
                    if (ImGui::Button("Переместить в клетку")) {
                        int newCage = shop.getFreeCage(shop.animals[selected_animal].species, false);
                        if (newCage != -1) {
                            shop.animals[selected_animal].cageId = newCage;
                            shop.logger.addLog("Животное " + shop.animals[selected_animal].name + " перемещено в " + shop.getCageTypeName(shop.animals[selected_animal].species) + " " + std::to_string(newCage));
                        }
                    }
                    ImGui::PopStyleColor(2);
                }
                
                if (!shop.animals[selected_animal].isAlive() || shop.animals[selected_animal].isSold()) {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.9f, 0.3f, 0.3f, 1.0f));
                    if (ImGui::Button("Удалить из списка")) {
                        shop.animals.erase(shop.animals.begin() + selected_animal);
                        selected_animal = -1;
                    }
                    ImGui::PopStyleColor(2);
                }
                
                if (selected_animal != -1 && selected_animal < shop.animals.size()) {
                    ImGui::Separator();
                    ImGui::Text("История:");
                    for (const auto& rec : shop.animals[selected_animal].history) {
                        ImGui::Text("- %s %s: %s", rec.date.c_str(), rec.time.c_str(), rec.status.c_str());
                    }
                }
            } else {
                if (selected_animal >= shop.animals.size()) selected_animal = -1;
                ImGui::Text("Выберите животное для редактирования.");
            }
            ImGui::EndChild();
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Товары")) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.6f, 0.2f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.7f, 0.3f, 1.0f));
            if (ImGui::Button("Заказать у поставщика")) show_buy_stock = true;
            ImGui::SameLine();
            if (ImGui::Button("Продать товар")) {
                show_sell_product = true;
                input_sell_product_customer_idx = 0;
                input_sell_product_cat_idx = 0;
                input_sell_product_idx = 0;
                input_sell_product_qty = 1;
            }
            ImGui::PopStyleColor(2);
            
            ImGui::Spacing();
            
            if (ImGui::BeginTable("table_products", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable)) {
                ImGui::TableSetupColumn("Название");
                ImGui::TableSetupColumn("Остаток");
                ImGui::TableSetupColumn("Цена (Закуп / Продажа)");
                ImGui::TableSetupColumn("Действие");
                ImGui::TableHeadersRow();

                for (int cat = 0; cat < 4; cat++) {
                    ProductCategory category = static_cast<ProductCategory>(cat);
                    const char* cat_name = (cat == 0) ? "КОРМА" : (cat == 1) ? "ИГРУШКИ" : (cat == 2) ? "КЛЕТКИ" : "МЕДИКАМЕНТЫ";
                    
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.2f, 1.0f), "--- %s ---", cat_name);

                    for (size_t i = 0; i < shop.products.size(); i++) {
                        auto& p = shop.products[i];
                        if (p.category == category) {
                            ImGui::TableNextRow();
                            ImGui::TableSetColumnIndex(0); ImGui::Text("%s", p.name.c_str());
                            ImGui::TableSetColumnIndex(1); ImGui::Text("%d", p.stock);
                            ImGui::TableSetColumnIndex(2); ImGui::Text("%.2f / %.2f", p.purchasePrice, p.price);
                            ImGui::TableSetColumnIndex(3);
                            
                            if (ImGui::SmallButton(("+ Купить" + p.name).c_str())) {
                                if (shop.shopBalance >= p.purchasePrice) {
                                    shop.shopBalance -= p.purchasePrice;
                                    p.stock += 1;
                                    shop.logger.addLog("Закуплено 1 ед. " + p.name + " за " + std::to_string((int)p.purchasePrice));
                                } else {
                                    shop.logger.addLog("Ошибка: Недостаточно средств для закупки " + p.name);
                                }
                            }
                        }
                    }
                }
                ImGui::EndTable();
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Поставщики")) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.6f, 0.2f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.7f, 0.3f, 1.0f));
            if (ImGui::Button("Добавить поставщика")) show_add_supplier = true;
            ImGui::PopStyleColor(2);
            
            ImGui::Spacing();
            if (ImGui::BeginTable("table_suppliers", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable)) {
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
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.6f, 0.2f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.7f, 0.3f, 1.0f));
            if (ImGui::Button("Добавить покупателя")) show_add_customer = true;
            ImGui::PopStyleColor(2);
            
            ImGui::Spacing();
            if (ImGui::BeginTable("table_customers", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable)) {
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
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.9f, 0.3f, 0.3f, 1.0f));
            if (ImGui::Button("Очистить журнал")) shop.logger.logs.clear();
            ImGui::PopStyleColor(2);
            ImGui::Spacing();
            for (const auto& log : shop.logger.logs) ImGui::Text("- %s", log.c_str());
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
    
    ImGui::EndChild();
    ImGui::End();

    if (show_sell_product) ImGui::OpenPopup("Продать товар");
    if (ImGui::BeginPopupModal("Продать товар", &show_sell_product, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::PushItemWidth(300);
        
        if (ImGui::BeginCombo("Покупатель", shop.customers.empty() ? "Нет" : shop.customers[input_sell_product_customer_idx].fullName.c_str())) {
            for (int i = 0; i < shop.customers.size(); i++) {
                if (ImGui::Selectable(shop.customers[i].fullName.c_str(), input_sell_product_customer_idx == i)) {
                    input_sell_product_customer_idx = i;
                }
            }
            ImGui::EndCombo();
        }
        
        const char* cat_names[] = { "Корма", "Игрушки", "Клетки", "Медикаменты" };
        if (ImGui::BeginCombo("Категория", cat_names[input_sell_product_cat_idx])) {
            for (int i = 0; i < 4; i++) {
                if (ImGui::Selectable(cat_names[i], input_sell_product_cat_idx == i)) {
                    input_sell_product_cat_idx = i;
                    input_sell_product_idx = -1;
                }
            }
            ImGui::EndCombo();
        }
        
        std::vector<int> available_indices;
        for (int i = 0; i < shop.products.size(); i++) {
            if ((int)shop.products[i].category == input_sell_product_cat_idx) available_indices.push_back(i);
        }

        std::string preview = "Выберите товар";
        if (input_sell_product_idx >= 0 && input_sell_product_idx < shop.products.size()) {
            preview = shop.products[input_sell_product_idx].name;
        }

        if (ImGui::BeginCombo("Товар", preview.c_str())) {
            for (int i : available_indices) {
                if (ImGui::Selectable(shop.products[i].name.c_str(), input_sell_product_idx == i)) {
                    input_sell_product_idx = i;
                }
            }
            ImGui::EndCombo();
        }
        
        ImGui::InputInt("Количество", &input_sell_product_qty);
        if (input_sell_product_qty < 1) input_sell_product_qty = 1;
        
        if (input_sell_product_idx >= 0 && input_sell_product_idx < shop.products.size()) {
            ImGui::Text("Сумма: %.2f руб.", shop.products[input_sell_product_idx].price * input_sell_product_qty);
        }
        ImGui::PopItemWidth();
        
        ImGui::Separator();
        
        if (ImGui::Button("Продать")) {
            if (input_sell_product_idx >= 0 && input_sell_product_idx < shop.products.size() && !shop.customers.empty()) {
                if (shop.sellItem(shop.products[input_sell_product_idx].id, input_sell_product_qty, shop.customers[input_sell_product_customer_idx].id)) {
                    show_sell_product = false;
                    ImGui::CloseCurrentPopup();
                }
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) {
            show_sell_product = false;
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

    if (show_sell_animal) ImGui::OpenPopup("Продать животное");
    if (ImGui::BeginPopupModal("Продать животное", &show_sell_animal, ImGuiWindowFlags_AlwaysAutoResize)) {
        if (selected_animal != -1) {
            ImGui::TextColored(ImVec4(0.8f, 0.8f, 1.0f, 1.0f), "Оформление продажи:");
            ImGui::Separator();
            
            ImGui::Text("Животное: %s (%s)", shop.animals[selected_animal].name.c_str(), GetBreedName(shop.animals[selected_animal].breed));
            ImGui::Text("Цена животного: %.2f руб.", shop.animals[selected_animal].price);
            
            ImGui::PushItemWidth(300);
            if (ImGui::BeginCombo("Покупатель", shop.customers.empty() ? "Нет" : shop.customers[input_sell_animal_customer_idx].fullName.c_str())) {
                for (int i = 0; i < shop.customers.size(); i++) {
                    if (ImGui::Selectable(shop.customers[i].fullName.c_str(), input_sell_animal_customer_idx == i)) {
                        input_sell_animal_customer_idx = i;
                    }
                }
                ImGui::EndCombo();
            }
            ImGui::PopItemWidth();
            
            ImGui::Checkbox("Продать с клеткой/вольером", &input_sell_with_cage);
            
            float total = shop.animals[selected_animal].price;
            if (input_sell_with_cage) {
                float cagePrice = shop.getCagePrice(shop.animals[selected_animal].species) * 0.5;
                ImGui::Text("Клетка (%s): %.2f руб.", shop.getCageTypeName(shop.animals[selected_animal].species).c_str(), cagePrice);
                total += cagePrice;
            }
            
            ImGui::Separator();
            ImGui::TextColored(ImVec4(1, 1, 0, 1), "ИТОГО К ОПЛАТЕ: %.2f руб.", total);
            ImGui::Separator();
            
            if (ImGui::Button("Оформить продажу", ImVec2(150, 30))) {
                if (shop.sellAnimal(shop.animals[selected_animal].id, shop.customers[input_sell_animal_customer_idx].id, input_sell_with_cage)) {
                    show_sell_animal = false;
                    ImGui::CloseCurrentPopup();
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Отмена", ImVec2(100, 30))) {
                show_sell_animal = false;
                ImGui::CloseCurrentPopup();
            }
        }
        ImGui::EndPopup();
    }

    if (show_buy_stock) ImGui::OpenPopup("Закупка товара");
    if (ImGui::BeginPopupModal("Закупка товара", &show_buy_stock, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::PushItemWidth(300);
        
        if (ImGui::BeginCombo("Поставщик", shop.suppliers.empty() ? "Нет" : shop.suppliers[input_buy_supplier_idx].name.c_str())) {
            for (int i = 0; i < shop.suppliers.size(); i++) if (ImGui::Selectable(shop.suppliers[i].name.c_str(), input_buy_supplier_idx == i)) input_buy_supplier_idx = i;
            ImGui::EndCombo();
        }
        
        const char* cat_names[] = { "Корма", "Игрушки", "Клетки", "Медикаменты" };
        if (ImGui::BeginCombo("Категория", cat_names[input_buy_cat_idx])) {
            for (int i = 0; i < 4; i++) {
                if (ImGui::Selectable(cat_names[i], input_buy_cat_idx == i)) {
                    input_buy_cat_idx = i;
                    input_buy_product_idx = -1;
                }
            }
            ImGui::EndCombo();
        }

        std::vector<int> available_indices;
        for (int i = 0; i < shop.products.size(); i++) {
            if ((int)shop.products[i].category == input_buy_cat_idx) available_indices.push_back(i);
        }

        std::string preview = "Выберите товар";
        if (input_buy_product_idx >= 0 && input_buy_product_idx < shop.products.size()) {
            preview = shop.products[input_buy_product_idx].name;
        }

        if (ImGui::BeginCombo("Товар", preview.c_str())) {
            for (int i : available_indices) {
                if (ImGui::Selectable(shop.products[i].name.c_str(), input_buy_product_idx == i)) {
                    input_buy_product_idx = i;
                }
            }
            ImGui::EndCombo();
        }

        ImGui::InputInt("Количество", &input_buy_qty);
        if (input_buy_qty < 1) input_buy_qty = 1;
        ImGui::PopItemWidth();

        if (input_buy_product_idx >= 0 && input_buy_product_idx < shop.products.size()) {
            ImGui::Text("Стоимость закупки: %.2f руб.", shop.products[input_buy_product_idx].purchasePrice * input_buy_qty);
        }
        ImGui::Separator();

        if (ImGui::Button("Закупить")) {
            if (input_buy_product_idx >= 0 && input_buy_product_idx < shop.products.size() && !shop.suppliers.empty()) {
                if (shop.buyStock(shop.products[input_buy_product_idx].id, shop.suppliers[input_buy_supplier_idx].id, input_buy_qty)) {
                    show_buy_stock = false; ImGui::CloseCurrentPopup();
                }
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) { show_buy_stock = false; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }

    if (show_buy_animal) ImGui::OpenPopup("Купить животное");
    if (ImGui::BeginPopupModal("Купить животное", &show_buy_animal, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::PushItemWidth(300);
        if (ImGui::BeginCombo("Поставщик", shop.suppliers.empty() ? "Нет" : shop.suppliers[input_buy_animal_sup_idx].name.c_str())) {
            for (int i = 0; i < shop.suppliers.size(); i++) if (ImGui::Selectable(shop.suppliers[i].name.c_str(), input_buy_animal_sup_idx == i)) input_buy_animal_sup_idx = i;
            ImGui::EndCombo();
        }
        
        const char* species_names[] = { "Собака", "Кот", "Попугай", "Рыбка", "Морская свинка" };
        if (ImGui::BeginCombo("Вид", species_names[input_buy_animal_species_idx])) {
            for (int i = 0; i < 5; i++) {
                if (ImGui::Selectable(species_names[i], input_buy_animal_species_idx == i)) {
                    input_buy_animal_species_idx = i;
                    input_buy_animal_breed_idx = 0;
                }
            }
            ImGui::EndCombo();
        }

        std::vector<AnimalBreed> available_breeds;
        std::vector<const char*> breed_names_vec;
        GetBreedsForSpecies(static_cast<AnimalSpecies>(input_buy_animal_species_idx), available_breeds, breed_names_vec);
        
        if (ImGui::BeginCombo("Порода", breed_names_vec[input_buy_animal_breed_idx])) {
            for (int i = 0; i < breed_names_vec.size(); i++) {
                if (ImGui::Selectable(breed_names_vec[i], input_buy_animal_breed_idx == i)) input_buy_animal_breed_idx = i;
            }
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
                    int freeCage = shop.getFreeCage(sp, true);
                    if (freeCage == -1) {
                        shop.logger.addLog("Ошибка: Нет свободных мест и недостаточно средств для " + shop.getCageTypeName(sp));
                    } else {
                        AnimalBreed br = available_breeds[input_buy_animal_breed_idx];
                        if (shop.buyAnimal(shop.suppliers[input_buy_animal_sup_idx].id, sp, br, input_buy_animal_name, freeCage, input_buy_animal_price)) {
                            input_buy_animal_name[0] = '\0';
                            input_buy_animal_price = 0.0f;
                            show_buy_animal = false; ImGui::CloseCurrentPopup();
                        }
                    }
                }
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) { show_buy_animal = false; ImGui::CloseCurrentPopup(); }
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
            input_cust_name[0] = '\0'; strcpy_s(input_cust_phone, "+375");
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
                input_sup_name[0] = '\0'; strcpy_s(input_sup_contact, "+375");
                show_add_supplier = false; ImGui::CloseCurrentPopup();
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена")) { show_add_supplier = false; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }
}