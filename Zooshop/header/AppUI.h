#pragma once
#include <vector>
#include <string>
#include "Animal.h"
#include "Product.h"
#include "Order.h"
#include "Supplier.h"
#include "Customer.h"
#include "ShopManager.h"

class AppUI {
public:
    ShopManager shop;
    int selected_animal = -1;
    
    bool show_buy_animal = false;
    bool show_add_product = false;
    bool show_add_customer = false;
    bool show_add_supplier = false;
    bool show_buy_stock = false;
    bool show_sell_animal = false;
    bool show_sell_product = false;
    bool show_move_animal = false;
    bool input_sell_with_cage = false;
    bool show_email_notification = false;
    bool show_save_notification = false;

    char input_name[128] = "";
    int input_species_idx = 0;
    int input_breed_idx = 0;
    float input_animal_price = 0.0f;

    char filter_animal[128] = "";
    
    char input_product_name[128] = "";
    int input_product_stock = 0;
    float input_product_purchase_price = 0.0f;
    float input_product_price = 0.0f;
    int input_product_cat_idx = 0;
    int input_product_species_idx = 0;
    int input_move_cage_id = 1;
    int input_customer_idx = 0;
    int input_sell_animal_customer_idx = 0;
    
    int input_sell_product_idx = 0;
    int input_sell_product_customer_idx = 0;
    int input_sell_product_qty = 1;

    char input_cust_name[128] = "";
    char input_cust_phone[128] = "+375";
    char input_sup_name[128] = "";
    char input_sup_contact[128] = "+375";
    
    int input_buy_product_idx = 0;
    int input_buy_supplier_idx = 0;
    int input_buy_qty = 1;
    int input_buy_cat_idx = 0;
    int input_sell_product_cat_idx = 0;
    
    int filter_species_idx = 0;
    int mail_animal_idx = 0;
    bool mail_sent_status = false;
    
    char input_buy_animal_name[128] = "";
    int input_buy_animal_sup_idx = 0;
    int input_buy_animal_species_idx = 0;
    int input_buy_animal_breed_idx = 0;
    float input_buy_animal_price = 0.0f;

    bool show_buy_cage = false;
    int input_buy_cage_species_idx = 0;
    float email_notification_timer = 0.0f;

    bool show_error_popup = false;
    std::string error_message = "";
    bool show_warning_popup = false;
    std::string warning_message = "";
    
    bool quiz_active = false;
    int quiz_answers[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    AnimalSpecies quiz_result_species;
    AnimalBreed quiz_result_breed;
    int quiz_created_animal_id = -1;
    bool quiz_completed = false;
    void RunQuiz();
    
    AppUI();
    void Render();
};