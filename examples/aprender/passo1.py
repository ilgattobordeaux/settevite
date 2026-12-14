K = 100
premio = 10.45
precos = [130, 115, 105, 90]

for preco in precos:
    ganho=max(preco-K, 0)
    lucro=ganho-premio
    print(f"Preço final {preco}: ganho {ganho:.2f}, lucro {lucro:.2f}")
