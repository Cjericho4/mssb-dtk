---
description: Best-effort rename of a matched function's placeholder symbol(s) to a real name, backed by evidence.
argument-hint: <function-name>
---

Replace the placeholder name of the function in `$ARGUMENTS` (or a placeholder it depends on: `fn_80008E00`, `fn_3_1CE90`, `lbl_...`, `jumptable_...`) with a real name that follows the conventions already used nearby. This is research, not a mechanical fix; "no rename, not enough evidence" is a valid outcome.

The function should already be 100%. If it isn't, say so and stop: its source may still change.

## Cheap path first

```
python tools/ghidra_query.py name NAME         # Ghidra name for the placeholder, if any
python tools/ghidra_query.py decomp NAME       # Ghidra's decompiler output
python tools/ghidra_rename.py plan --kind func # grep the plan for NAME
```

A name proposed by the plan is the answer once it makes sense against the function body (Ghidra names come from several authors). If it is skipped or absent, research by hand.

## Evidence

More than one of these agreeing makes a name trustworthy:
- what the body calls (calls to real-named functions are the strongest signal), and which structs, fields and enums it touches;
- who calls it and how (dispatch table, per-frame update, getter/setter);
- the file's purpose in `docs/file_map.md` and its named neighbours; be more careful in `inferred` files;
- the naming style already used around it.

## Confidence

- **High** (clear purpose, more than one signal): apply.
- **Medium** (one signal, or only consistent with the file's theme): propose and say what's uncertain; apply only if the user asked for renames to be applied.
- **Low**: leave the placeholder and say what evidence is missing. A wrong name misleads every later reader.

## Applying

1. Make it a legal C identifier (`ghidra_rename.sanitize`).
2. Check for collisions in the configs (as `ghidra_rename.build_plan` does); pick another name rather than overwrite.
3. Change `config/*/symbols.txt` and every `src`/`include` use together.
4. Rebuild and re-diff. Every score must be unchanged; any change means the rename went wrong.

One function per run, plus symbols it references that you gathered solid evidence for. Report old → new with evidence, proposals not applied, and placeholders left alone with the reason.
