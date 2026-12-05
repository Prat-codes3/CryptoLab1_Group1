
import random
import time
from sympy import isprime

def miller_rabin(n, rounds=16):
    if n < 2:
        return False
    if n in (2, 3):
        return True
    if n % 2 == 0:
        return False

    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1

    for _ in range(rounds):
        a = random.randrange(2, n - 1)
        x = pow(a, d, n)

        if x in (1, n - 1):
            continue

        for _ in range(s - 1):
            x = pow(x, 2, n)
            if x == n - 1:
                break
        else:
            return False

    return True


start = time.time()
tested = 0

while True:
    n = random.getrandbits(512) | (1 << 511) | 1
    tested += 1

    if miller_rabin(n):
        break

elapsed = time.time() - start

print("\n--- 512-BIT PRIME GENERATION ---")
print("Generated Prime:", n)
print("Actual Bit Length:", n.bit_length())
print("Candidates Tested:", tested)
print("Miller-Rabin Rounds: 16")
print("Execution Time:", round(elapsed, 6), "seconds")

print("\n--- VERIFICATION ---")
print("512-bit Check:", n.bit_length() == 512)
print("Miller-Rabin:", miller_rabin(n))
print("SymPy Verification:", isprime(n))

if n.bit_length() == 512 and miller_rabin(n) and isprime(n):
    print("\nRESULT: PRIME VERIFIED SUCCESSFULLY")
else:
    print("\nRESULT: VERIFICATION FAILED")
