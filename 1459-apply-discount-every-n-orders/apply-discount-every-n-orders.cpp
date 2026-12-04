class Cashier {
    std::vector<int> product_to_price;
    double discount;
    int lucky;
    int counter;
public:
    Cashier(int n, double discount, vector<int>& products, vector<int>& prices): product_to_price(201), discount{discount}, lucky{n}, counter{1} {
        for (auto i = 0; i < products.size(); ++i) {
            product_to_price[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        int total = 0;
        for (auto i = 0; i < product.size(); ++i) {
            total += amount[i]*product_to_price[product[i]];
        }
        double bill = total;
        if (counter == lucky) {
            bill *= (100 - discount) / 100;
            counter = 1;
        } else ++counter;

        return bill;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */
