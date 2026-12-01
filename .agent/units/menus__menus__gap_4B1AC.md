
## Saved Challenge team

fn_2_5163C restores side zero from all nine Challenge lineup entries. It reads each character ID, copies the corresponding 0xA0-byte stats row field by field through COPY_STATS_ROW, and writes the saved order to both menu and game lineup records. It sets the other two order bytes to the physical slot. fn_2_51A1C handles the two-page roster confirmation.
