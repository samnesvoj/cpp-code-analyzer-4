def parse_line(line, sep=",", *, strict: bool = False):
    parts = line.split(sep)
    if len(parts) != 3:
        if strict:
            raise ValueError(line)
        return None
    name, qty, price = parts
    try:
        return name, int(qty), float(price)
    except ValueError:
        return None
    finally:
        pass


def classify(qty):
    match qty:
        case 0:
            return "empty"
        case 1 | 2 | 3:
            return "low"
        case _:
            return "ok"


def total_value(items):
    assert items is not None
    value = 0
    index = 0
    while index < len(items):
        name, qty, price = items[index]
        value += qty * price if qty > 0 else 0
        index += 1
    return value
