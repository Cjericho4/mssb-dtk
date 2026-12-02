"""Canonicalize two CR0 operand aliases for the local m2c PowerPC comparison pattern."""
import re

# DTK may prefix each instruction with its address and word. Keep the complete line
# except for the three operand tokens. Labels, other CR fields, comments and control
# transfers between the compare and cror do not establish this adjacent pair.
PREFIX = r"^(?:[ \t]*/\*[ \t]*[0-9A-Fa-f]+[ \t]+[0-9A-Fa-f]+(?:[ \t]+[0-9A-Fa-f]{2}){4}[ \t]*\*/)?[ \t]*"
TAIL = r"[ \t]*(?:(?:\#|//)[^\r\n]*|/\*[^\r\n]*\*/)?[ \t]*(?:\r?\n)?\Z"
FPR = r"f(?:[0-9]|[12][0-9]|3[01])"
COMPARE = re.compile(PREFIX + r"fcmpo[ \t]+cr0[ \t]*,[ \t]*" + FPR + r"[ \t]*,[ \t]*" + FPR + TAIL)
DISJUNCTION = re.compile(PREFIX + r"cror[ \t]+(eq)[ \t]*,[ \t]*(lt|gt)[ \t]*,[ \t]*(eq)" + TAIL)


def normalize_cror(assembly):
    """Return m2c input with adjacent fcmpo/cror aliases written as identical CR bit indices."""
    previous_compare = False
    result = []
    for line in assembly.splitlines(keepends=True):
        hit = DISJUNCTION.match(line) if previous_compare else None
        if hit:
            middle = "0" if hit.group(2) == "lt" else "1"
            for group, replacement in ((3, "2"), (2, middle), (1, "2")):
                start, end = hit.span(group)
                line = line[:start] + replacement + line[end:]
        previous_compare = bool(COMPARE.match(line))
        result.append(line)
    return "".join(result)
