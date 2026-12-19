"""
generate_milk_data.py
Generates a synthetic dairy-herd milk-yield dataset.

Usage:
    python data_scripts/generate_milk_data.py              # writes data/milk_data.csv
    python data_scripts/generate_milk_data.py --shuffle    # rows in random order

Output columns:
    animal_id, day_idx, morning_L, evening_L, fat_pct, snf_pct, breed, lactation_no

    day_idx : days since 2023-01-01 (0..1094)
    breed   : 0 = Holstein, 1 = Sahiwal, 2 = Cholistani, 3 = Nili-Ravi

Model: each animal follows a 365-day cycle (305 days of lactation, 60 dry days).
Yield rises linearly to a peak at day 60 and then decays exponentially. Breed, animal
productivity, calving offset and daily noise are randomised with a fixed seed, so the
output is reproducible.
"""
import argparse
import csv
import math
import os
import random

NUM_ANIMALS = 150
NUM_DAYS = 365 * 3          # three years
MISS_PROB = 0.02            # probability that a day has no record

# breed: (peak daily yield in litres, fat %, SNF %)
BREEDS = {
    "Holstein":    (32.0, 3.6, 8.5),
    "Sahiwal":     (16.0, 4.6, 8.9),
    "Cholistani":  (14.0, 4.4, 8.8),
    "Nili-Ravi":   (18.0, 6.5, 9.1),
}

LACTATION_DAYS = 305        # days in milk
DRY_DAYS = 60               # dry period: no milk length in days
CYCLE = LACTATION_DAYS + DRY_DAYS
PEAK_DAY = 60               # peak yield, days after calving


def daily_yield(base, t):
    """Expected total yield (litres) on day t of the lactation cycle (0..364)."""
    if t >= LACTATION_DAYS:
        return 0.0                                   # dry period: no milk
    if t < PEAK_DAY:
        return base * (0.6 + 0.4 * t / PEAK_DAY)     # ramp up to the peak
    return base * math.exp(-0.004 * (t - PEAK_DAY))  # phir dheere girta hua


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="data/milk_data.csv")
    ap.add_argument("--shuffle", action="store_true")
    args = ap.parse_args()

    random.seed(42)  # fixed seed: identical dataset on every run

    animals = []
    names = list(BREEDS.keys())
    for aid in range(1, NUM_ANIMALS + 1):
        breed = random.choice(names)
        animals.append({
            "id": aid,
            "breed": breed,
            "skill": random.uniform(0.8, 1.2),       # per-animal productivity factor
            "offset": random.randint(0, CYCLE - 1),  # staggered calving dates
        })

    rows = []
    for a in animals:
        base, fat, snf = BREEDS[a["breed"]]
        base *= a["skill"]
        for d in range(NUM_DAYS):
            if random.random() < MISS_PROB:
                continue
            pos = (d + a["offset"]) % CYCLE
            lact_no = (d + a["offset"]) // CYCLE + 1
            total = daily_yield(base, pos)
            if total > 0:
                total *= random.uniform(0.92, 1.08)  # daily noise
            morning = round(total * 0.55, 2)
            evening = round(total * 0.45, 2)
            f = round(fat + random.uniform(-0.3, 0.3), 2) if total > 0 else 0.0
            s = round(snf + random.uniform(-0.2, 0.2), 2) if total > 0 else 0.0
            rows.append([a["id"], d, morning, evening, f, s,
                         names.index(a["breed"]), lact_no])

    if args.shuffle:
        random.shuffle(rows)

    os.makedirs(os.path.dirname(args.out) or ".", exist_ok=True)   # create data/ if missing
    with open(args.out, "w", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["animal_id", "day_idx", "morning_L", "evening_L",
                    "fat_pct", "snf_pct", "breed", "lactation_no"])
        w.writerows(rows)

    print(f"Written {len(rows)} records to {args.out}")


if __name__ == "__main__":
    main()
