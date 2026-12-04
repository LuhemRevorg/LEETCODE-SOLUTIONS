class ProductOfNumbers {
    int curr_product;
    std::vector<int> prod;
    int last_idx_zero;
public:
    ProductOfNumbers(): curr_product{1}, last_idx_zero{-1} {
        prod.emplace_back(1);
    }
    
    void add(int num) {
        if (num == 0) {
            prod.emplace_back(1);
            last_idx_zero = prod.size()-1;
        } else {
            prod.emplace_back(prod.back()*num);
        }
    }
    
    int getProduct(int k) {
        if ((int)(prod.size() - k) <= last_idx_zero) return 0;
        // [3,0,2,5,4]
        // [3,3,6,30,120]
        // 120 / 
        return prod.back() / prod[prod.size() - k - 1];
    }
};

/**
 * Your ProductOfNumbers object will be instantiated and called as such:
 * ProductOfNumbers* obj = new ProductOfNumbers();
 * obj->add(num);
 * int param_2 = obj->getProduct(k);
 */
