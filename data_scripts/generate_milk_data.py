"""
generate_milk_data.py
Dairy farm ka synthetic milk-yield dataset banata hai.

Chalane ka tareeqa:
    python data_scripts/generate_milk_data.py                (default: data/milk_data.csv)
    python data_scripts/generate_milk_data.py --shuffle      (rows random order mein)

Output columns:
    animal_id,date,day_idx,morning_L,evening_L,fat_pct,snf_pct,breed,lactation_no
"""
import argparse
import csv
import math
import random
from datetime import date, timedelta

NUM_ANIMALS = 150
NUM_DAYS = 365 * 3          # 3 saal
START_DATE = date(2023, 1, 1)
MISS_PROB = 0.02            # 2% din record miss (realistic)

# breed: (average daily yield liters at peak, fat %, snf %)
BREEDS = {
    "Holstein":    (32.0, 3.6, 8.5),
    "Sahiwal":     (16.0, 4.6, 8.9),
    "Cholistani":  (14.0, 4.4, 8.8),
    "Nili-Ravi":   (18.0, 6.5, 9.1),
}

LACTATION_DAYS = 305        # itne din doodh
DRY_DAYS = 60               # phir itne din dry period
CYCLE = LACTATION_DAYS + DRY_DAYS
PEAK_DAY = 60               # calving ke ~60 din baad peak


def daily_yield(base, t):
    """t = calving ke baad ka din (0..364). Returns total liters for that day."""
    if t >= LACTATION_DAYS:
        return 0.0                                   # dry period
    if t < PEAK_DAY:
        return base * (0.6 + 0.4 * t / PEAK_DAY)     # peak tak barhta hua
    return base * math.exp(-0.004 * (t - PEAK_DAY))  # phir dheere girta hua


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="data/milk_data.csv")
    ap.add_argument("--shuffle", action="store_true")
    args = ap.parse_args()

    random.seed(42)  # fixed seed => har baar same data (reproducible)

    animals = []
    names = list(BREEDS.keys())
    for aid in range(1, NUM_ANIMALS + 1):
        breed = random.choice(names)
        animals.append({
            "id": aid,
            "breed": breed,
            "skill": random.uniform(0.8, 1.2),       # har janwar thora alag
            "offset": random.randint(0, CYCLE - 1),  # sab ek saath calve nahi karte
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
                total *= random.uniform(0.92, 1.08)  # roz ka noise
            morning = round(total * 0.55, 2)
            evening = round(total * 0.45, 2)
            f = round(fat + random.uniform(-0.3, 0.3), 2) if total > 0 else 0.0
            s = round(snf + random.uniform(-0.2, 0.2), 2) if total > 0 else 0.0
            dt = START_DATE + timedelta(days=d)
            rows.append([a["id"], dt.isoformat(), d, morning, evening, f, s,
                         a["breed"], lact_no])

    if args.shuffle:
        random.shuffle(rows)

    with open(args.out, "w", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["animal_id", "date", "day_idx", "morning_L", "evening_L",
                    "fat_pct", "snf_pct", "breed", "lactation_no"])
        w.writerows(rows)

    print(f"Written {len(rows)} records to {args.out}")


if __name__ == "__main__":
    main()
