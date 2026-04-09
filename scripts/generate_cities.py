#!/usr/bin/env python3

import sys
import random

def generate_cities(n, filename, seed=42):
    random.seed(seed)

    with open(filename, 'w') as f:
        for i in range(n):
            x = random.uniform(0, 100)
            y = random.uniform(0, 100)
            f.write(f"{i} {x:.2f} {y:.2f} City_{i}\n")

    print(f"Generated {n} cities in {filename}")

if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("Usage: generate_cities.py <num_cities> <output_file>")
        sys.exit(1)

    n = int(sys.argv[1])
    filename = sys.argv[2]
    generate_cities(n, filename)
