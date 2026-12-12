# menus/menus/text_78F78  (.text 99.92%, 16/17 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_7AE3C | partial | 99.78 | CPU captain highlight registers |

## fn_2_7AE3C

The 4540-byte body matches except for the first captain highlight. The target computes the first handle in r0 and the port in r22. MWCC picks r22 and r23. Reusing cpuPort, changing the conditional, widening the local or changing the channel to int did not fix it. Preserve signed mapping reads to fully unroll the captain search.
