#ifndef PRODUCTS_H
#define PRODUCTS_H

#include <string>
#include <vector>

const std::string PRODUCTS_DIR = "products";
const std::string PRODUCTS_FILE = PRODUCTS_DIR + "/products.txt";

struct Product
{
    int id;
    std::string name, category;
    double price;
    int stock;
};

void ensureProductsFile();
std::vector<Product> loadProducts();
void saveProducts(const std::vector<Product> &data);
void showProducts();
int nextProductId(const std::vector<Product> &data);
void addProduct();
void editProduct();
void deleteProduct();
void productMenu();

#endif
