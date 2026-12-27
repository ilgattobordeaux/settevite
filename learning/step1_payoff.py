K = 100
premium = 10.45
prices = [130, 115, 105, 90]

for price in prices:
    gain=max(price-K, 0)
    profit=gain-premium
    print(f"Final price {price}: gain {gain:.2f}, profit {profit:.2f}")
