#pragma once
#include <vector>
#include <string>
#include "Animal.h"
#include "Product.h"
#include "Order.h"
#include "Supplier.h"
#include "Customer.h"
#include "ShopManager.h"

struct TempOrderItem { 
    int prodId; 
    int qty; 
    double price; 
    bool is_animal; 
};

class AppUI {
public:
    ShopManager shop;
    
    int selected_animal = -1;
    
    bool show_add_animal = false;
    bool show_edit_animal = false;
    bool show_add_product = false;
    bool show_add_order = false;
    bool show_add_customer = false;
    bool show_add_supplier = false;
    bool show_buy_stock = false;

    char input_name[128] = "";
    int input_species_idx = 0;
    char input_status[128] = "";
    int input_supplier_idx = 0;
    float input_animal_price = 0.0f;
    
    char input_product_name[128] = "";
    char input_product_cat[128] = "";
    int input_product_stock = 0;
    float input_product_purchase_price = 0.0f;
    float input_product_price = 0.0f;
    int input_product_cat_idx = 0;
    int input_product_species_idx = 0;

    int input_customer_idx = 0;
    int input_animal_idx = 0;
    int input_order_product_idx = 0;
    int input_order_qty = 1;
    int input_order_animal_idx = 0;
    bool show_buy_animal = false;
    int input_buy_animal_sup_idx = 0;
    int input_buy_animal_species_idx = 0;
    char input_buy_animal_name[128] = "";
    float input_buy_animal_price = 0.0f;

    std::vector<TempOrderItem> current_cart;
    double current_cart_total = 0.0;

    char input_cust_name[128] = "";
    char input_cust_phone[128] = "";
    
    char input_sup_name[128] = "";
    char input_sup_contact[128] = "";
    
    int input_buy_product_idx = 0;
    int input_buy_supplier_idx = 0;
    int input_buy_qty = 1;

    AppUI();
    void Render();
};