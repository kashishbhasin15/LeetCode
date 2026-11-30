


// typedef struct {
    
// } Cashier;


// Cashier* cashierCreate(int n, int discount, int* products, int productsSize, int* prices, int pricesSize) {
    
// }

// double cashierGetBill(Cashier* obj, int* product, int productSize, int* amount, int amountSize) {
    
// }

// void cashierFree(Cashier* obj) {
    
// }

// /**
//  * Your Cashier struct will be instantiated and called as such:
//  * Cashier* obj = cashierCreate(n, discount, products, productsSize, prices, pricesSize);
//  * double param_1 = cashierGetBill(obj, product, productSize, amount, amountSize);
 
//  * cashierFree(obj);
// */



typedef struct {
    int n;
    int count;
    int discount;
    int *prices;
    int *product;
    int size;
} Cashier;

Cashier* cashierCreate(int n, int discount, int* products, int productsSize, int* prices, int pricesSize) {

    Cashier* obj = (Cashier*)malloc(sizeof(Cashier));

    obj->n = n;
    obj->count = 0;
    obj->discount = discount;
    obj->size = productsSize;

    obj->prices = (int*)malloc(sizeof(int) * 201);
    obj->product = (int*)malloc(sizeof(int) * 201);

    for(int i = 0; i < productsSize; i++)
    {
        obj->product[products[i]] = prices[i];
    }

    return obj;
}

double cashierGetBill(Cashier* obj, int* product, int productSize, int* amount, int amountSize) {

    obj->count++;

    double total = 0;

    for(int i = 0; i < productSize; i++)
    {
        total += obj->product[product[i]] * amount[i];
    }

    if(obj->count % obj->n == 0)
    {
        total = total - (total * obj->discount / 100.0);
    }

    return total;
}

void cashierFree(Cashier* obj) {
    free(obj->prices);
    free(obj->product);
    free(obj);
}
