import myengine
import csv

data = []


with open("AAPL_NVDA_TSLA.csv", newline="", encoding="utf-8") as f:
    reader = csv.reader(f)
    for row in reader:
        if(row[1]=='AAPL'):
            continue
        data.append([(row[1]), (row[2]), (row[3])])

for i in range(1,len(data)):
    for j in range(len(data[i])):
        if data[i][j] == '':
            data[i][j]=data[i-1][j]

data = data[::-1]

past_prices = []
for i in range(len(data[0])):
    past_prices.append([])

for i in range(0,len(data)):
    for j in range(len(data[i])):
        past_prices[j].append(float(data[i][j]))

print(past_prices)

portfolio = [50, 50, 50, 10000]

for i in range(200, -1, -1):
    portfolio = myengine.adjust(portfolio, past_prices, i)
    print(portfolio)