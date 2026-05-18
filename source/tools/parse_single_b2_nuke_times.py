import json

def format_timestamp(ms):
    minutes = ms // 60000
    seconds = (ms % 60000) // 1000
    millis  = ms % 1000

    base = f"{seconds}.{millis:03d}".rstrip("0")

    if base.endswith("."):
        base = base[:-1]

    if minutes == 0:
        return base
    else:
        ts = f"{minutes}:{seconds:02d}.{millis:03d}"
        ts = ts.rstrip("0")

        if ts.endswith("."):
            ts = ts[:-1]

        return ts

# TODO: generate all player counts in one go
def generate_single_vector(file):
    with open(file, "r") as f:
        data = json.load(f)

    round_data = data["round_data"]

    entries = []
    for key in sorted(round_data.keys(), key=lambda x: int(x)):
        duration_ms = round_data[key]["duration"]
        ts = format_timestamp(duration_ms)
        entries.append(f'\t{{ "{key}", "{ts}" }},')

    cpp = "std::vector<table_entry_t> nuke_times =\n{\n"
    cpp += "\n".join(entries)
    cpp += "\n};"

    return cpp

if __name__ == "__main__":
    print(generate_single_vector("round_times.json"))
    input("Press Enter key to exit...")