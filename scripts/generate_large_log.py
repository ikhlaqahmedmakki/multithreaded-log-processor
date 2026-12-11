import os
import random

def generate_log():
    data_dir = "data"
    os.makedirs(data_dir, exist_ok=True)
    filepath = os.path.join(data_dir, "large_sample.log")
    
    levels = ["INFO", "WARN", "ERROR"]
    weights = [0.7, 0.2, 0.1]
    
    print(f"Generating ~5 million log lines to {filepath}...")
    total_lines = 5_000_000
    batch_size = 100_000
    
    with open(filepath, "w", encoding="utf-8") as f:
        for i in range(0, total_lines, batch_size):
            batch = []
            for _ in range(min(batch_size, total_lines - i)):
                lvl = random.choices(levels, weights=weights)[0]
                batch.append(f"[2026-12-11 12:34:56] [{lvl}] This is a sample log message number {random.randint(1, 1000000)}\n")
            f.writelines(batch)
            print(f"Progress: {min(i + batch_size, total_lines)} / {total_lines} lines written", end="\r")
            
    print("\nLog file generation complete.")

if __name__ == "__main__":
    generate_log()
