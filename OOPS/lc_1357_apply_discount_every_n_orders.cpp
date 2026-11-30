


class Cashier {
public:
    unordered_map<int, int> product_price;
    int i = 0;
    int count;
    int discount;
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->count = n;
        this->discount = discount;

        int size = products.size();
        for (int i = 0; i < size; i++) {
            product_price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        i+=1;

        int num_products = product.size();

        double total = 0;
        for(int i = 0; i < num_products; i++){
            total += (product_price[product[i]] * amount[i]);
        }

        if(i % count == 0){
            return total - (discount/100.0 * total);
        }
        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */
