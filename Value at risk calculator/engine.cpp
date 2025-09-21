#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <pybind11/pybind11.h>

namespace py = pybind11;

using namespace std;

const int num_stocks = 3; //hardcoded value
double balance = 10000;

vector<double> returns; //weighted returns
vector<double> port_sum;
vector<double> quantity;

vector<double> past_price[num_stocks];
double current_price[num_stocks];

vector<vector<string>> readCSV(const string& filename) {
    vector<vector<string>> data;
    ifstream file(filename);
    
    if (!file.is_open()) {
        cerr << "Failed to open file: " << filename << endl;
        return data;
    }

    string line;
    while (getline(file, line)) {
        vector<string> row;
        stringstream ss(line);
        string cell;

        while (getline(ss, cell, ',')) {
            row.push_back(cell);
        }

        data.push_back(row);
    }
    data.erase(data.begin()); 

    file.close();
    return data;
}

double stringToDouble(const string& str) {
    try {
        return stod(str);
    } catch (const invalid_argument& e) {
        cerr << "Invalid argument: " << str << endl;
        return 0.0;
    } catch (const out_of_range& e) {
        cerr << "Out of range: " << e.what() << endl;
        return 0.0;
    }
}

vector<double> extractReturns(vector<vector<string>> data, int c){
    vector<double> returns;
    for(int i = 1; i < data.size(); i++){
        returns.push_back(  (stringToDouble(data[i][c]) - stringToDouble(data[i-1][c])  )/  stringToDouble(data[i-1][c])  );
    }
    return returns;
}

double mean(vector<double> data){
    double sum = 0;
    for(double i : data)sum+=i;
    return sum/data.size();
}

double variance(vector<double> data){
    double m = mean(data);
    double sum = 0;
    for(double i : data)sum+=(i-m)*(i-m);
    return sum/(data.size()-1);
}

double VaR(vector<double> data, double time, int confidence){
    double avg = mean(data);
    double std = sqrt(variance(data));
    double za = (confidence == 95) ? 1.645 : 2.33;
    return -(avg*time - za*std*sqrt(time));
}

double historical_VaR(vector<double> data, int confidence){
    vector<double> dummy;
    for(double i : data)dummy.push_back(i);
    sort(dummy.begin(), dummy.end());
    return (confidence == 99)? dummy[(dummy.size()-1)/100] : dummy[(dummy.size()-1)/20];
}

//k is length, o is offset (0 meaning no offset, 1 meaning exclude most recent)
double SMA(vector<double> data, int k, int o){
    // if(k >= ((int)data.size())-o)cout<<"err";
    k = min(k, ((int)data.size())-o);
    // cout<<data.size()-o-k<<"\n";
    // cout<<k<<"\n";

    double sum = 0;
    for(int i = (int)data.size()-1-o ; i >= ((int)data.size()-o-k); i--){
        // cout<<i<<" "<<data.size()-1-o<<" "<<data.size()-o-k<<"\n";
        sum+=data[i];
    }
    return sum / k;

}

double sharpe(vector<double> data, double Rf){
    double Rp = mean(data)*252;
    double std = sqrt(variance(data) * 252);
    return (Rp-Rf)/std;
}

//last one is balance
vector<double> adjustments(vector<double>& portfolio, vector<vector<double>> past_prices, int o){
    int S= portfolio.size()-1;
    int a=50,b=20;
    double qty=5;
    for(int i = 0 ; i < past_prices.size(); i++){
        // cout<<i<<" "<<SMA(past_prices[i], 200)<<" "<<SMA(past_prices[i], 50)<<"\n";
        if(SMA(past_prices[i], a, o) > SMA(past_prices[i], b, o) * 1.001 && SMA(past_prices[i], a, o+1) < SMA(past_prices[i], b, o+1)){
            portfolio[S]+=past_prices[i][o]*min(qty, portfolio[i]);
            portfolio[i]=max(0., portfolio[i]-qty);
        }
        else if(SMA(past_prices[i], a, o) < SMA(past_prices[i], b, o) *0.999 && SMA(past_prices[i], a, o+1) > SMA(past_prices[i], b, o+1)){
            portfolio[i]+=min(qty, portfolio[S]/past_prices[i][o]);
            portfolio[S]-=min(past_prices[i][o]*qty, portfolio[S]);
        }
    }
    return portfolio;
}

#if 0
int main() {
    quantity = {50, 50, 50}; //temp hard-coded weights for aapl, nvda, tsla
    auto stock = readCSV("AAPL_NVDA_TSLA.csv");
    for(int i = 1 ; i < stock.size(); i++){
        for(int j = 0 ; j < stock[0].size(); j++){
            if(stock[i][j] == "")stock[i][j]=stock[i-1][j];
        }
    }
    reverse(stock.begin(), stock.end());

    //SMA suggestions
    for(int i = 0; i < num_stocks; i++)
        for(int j = 0 ; j < stock.size(); j++)past_prices[i].push_back(0);
        
    for(int i = 0 ; i < stock.size(); i++){
        for(int j = 1 ; j < stock[0].size(); j++){
            past_prices[j-1][i] = stringToDouble(stock[i][j]);
            if(i==stock.size()-1)current_price[j-1]=stringToDouble(stock[i][j]);
        }
    }


    // cout<<"AAPL: " << SMA(past_prices[0], 200, 0) << " "<< SMA(past_prices[0], 50, 0)<<"\n";
    // cout<<"NVDA: " << SMA(past_prices[1], 200, 0) << " "<< SMA(past_prices[1], 50, 0)<<"\n";
    // cout<<"TSLA: " << SMA(past_prices[2], 200, 0) << " "<< SMA(past_prices[2], 50, 0)<<"\n";
    // cout<<"AAPL: " << ((SMA(past_prices[0], 200) > SMA(past_prices[0], 50))? "Death signal\n" : "Golden cross\n");
    // cout<<"NVDA: " << ((SMA(past_prices[1], 200) > SMA(past_prices[1], 50))? "Death signal\n" : "Golden cross\n");
    // cout<<"TSLA: " << ((SMA(past_prices[2], 200) > SMA(past_prices[2], 50))? "Death signal\n" : "Golden cross\n");

    //VaR/Sharpe
    for(int i = 0 ; i < past_prices[0].size(); i++){
        double sum = 0;
        for(int j = 0 ; j < num_stocks; j++){
            sum+=quantity[j]*past_prices[j][i];
        }
        port_sum.push_back(sum);
    }

    for(int i = 1; i < port_sum.size(); i++){
        returns.push_back(port_sum[i]/port_sum[i-1] - 1);
    }


    // cout<<VaR(returns, 1, 99)<<"\n";
    // cout<<historical_VaR(returns, 99)<<"\n";
    // cout<<sharpe(returns, 0)<<"\n";

    // for(double i : aapl)cout<<i<<" ";
    
    int yeah = 0;
    double maxdif = 0;
    double mindif = 0;
    for(int i = 198; i >= 0; i--){
        adjustments(i);
        int N = past_prices[0].size();
        double sum = quantity[0]*past_prices[0][N-1-i]+quantity[1]*past_prices[1][N-1-i]+quantity[2]*past_prices[2][N-1-i]+balance;
        double sum2 = 50*past_prices[0][N-1-i]+50*past_prices[1][N-1-i]+50*past_prices[2][N-1-i]+10000;
        // double sum = 0, sum2 = 0;
        cout<<i<<"\t"<<quantity[0]<<"\t"<<quantity[1]<<"\t"<<quantity[2]<<"\t"<<balance<<"\t"<<sum<<"\t"<<sum2<<"\t"<<(sum>=sum2)<<"\n";
        yeah+=(sum>=sum2);
        maxdif = max(maxdif, sum-sum2);
        mindif = min(mindif, sum-sum2);
    }
    cout<<yeah<<" "<<maxdif<<" "<<mindif;
    return 0;
}
#endif