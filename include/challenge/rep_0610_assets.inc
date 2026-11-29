/* Character model and animation descriptors used by the Challenge preview loader. */
#include "Unknown/disk_file_desc.h"
#include "game/compressed_disk_read.h"

typedef struct ChallengeNamedFile {
    const char* path;
    u32 sizeFlags;
    u32 discOffset;
    u32 compressedSize;
} ChallengeNamedFile;

typedef union ChallengePreviewFiles {
    ChallengeNamedFile banks[2][54][19];
    CompressedDiskRead namedFiles[2 * 54 * 19];
} ChallengePreviewFiles;
STATIC_ASSERT(sizeof(ChallengePreviewFiles) == 0x8040);

typedef union ChallengeDiscResource {
    DiskFileDesc disc;
    CompressedDiskRead transfer;
} ChallengeDiscResource;
STATIC_ASSERT(sizeof(ChallengeDiscResource) == 0x10);

/* The named paths are stored in this unit's original read-only data. */
extern const char lbl_1_rodata_91C[], lbl_1_rodata_934[], lbl_1_rodata_94C[];
extern const char lbl_1_rodata_960[], lbl_1_rodata_974[], lbl_1_rodata_988[];
extern const char lbl_1_rodata_99C[], lbl_1_rodata_9B0[], lbl_1_rodata_9C4[];
extern const char lbl_1_rodata_9D8[], lbl_1_rodata_9F0[], lbl_1_rodata_A08[];
extern const char lbl_1_rodata_A20[], lbl_1_rodata_A38[], lbl_1_rodata_A50[];
extern const char lbl_1_rodata_A68[], lbl_1_rodata_A80[], lbl_1_rodata_A98[];
extern const char lbl_1_rodata_AB0[], lbl_1_rodata_AC8[], lbl_1_rodata_AE0[];
extern const char lbl_1_rodata_AF8[], lbl_1_rodata_B0C[], lbl_1_rodata_B20[];
extern const char lbl_1_rodata_B34[], lbl_1_rodata_B48[], lbl_1_rodata_B5C[];
extern const char lbl_1_rodata_B70[], lbl_1_rodata_B84[], lbl_1_rodata_B9C[];
extern const char lbl_1_rodata_BB4[], lbl_1_rodata_BCC[], lbl_1_rodata_BE4[];
extern const char lbl_1_rodata_BFC[], lbl_1_rodata_C14[], lbl_1_rodata_C2C[];
extern const char lbl_1_rodata_C44[], lbl_1_rodata_C5C[], lbl_1_rodata_C74[];
extern const char lbl_1_rodata_C8C[], lbl_1_rodata_CA4[], lbl_1_rodata_CB8[];
extern const char lbl_1_rodata_CCC[], lbl_1_rodata_CE0[], lbl_1_rodata_CF4[];
extern const char lbl_1_rodata_D08[], lbl_1_rodata_D1C[], lbl_1_rodata_D30[];
extern const char lbl_1_rodata_D48[], lbl_1_rodata_D60[], lbl_1_rodata_D78[];
extern const char lbl_1_rodata_D90[], lbl_1_rodata_DA8[], lbl_1_rodata_DC0[];
extern const char lbl_1_rodata_DD8[], lbl_1_rodata_DF0[], lbl_1_rodata_E08[];
extern const char lbl_1_rodata_E20[], lbl_1_rodata_E38[], lbl_1_rodata_E50[];
extern const char lbl_1_rodata_E64[], lbl_1_rodata_E78[], lbl_1_rodata_E8C[];
extern const char lbl_1_rodata_EA0[], lbl_1_rodata_EB4[], lbl_1_rodata_EC8[];
extern const char lbl_1_rodata_EDC[], lbl_1_rodata_EF4[], lbl_1_rodata_F0C[];
extern const char lbl_1_rodata_F24[], lbl_1_rodata_F3C[], lbl_1_rodata_F54[];
extern const char lbl_1_rodata_F6C[], lbl_1_rodata_F84[], lbl_1_rodata_F9C[];
extern const char lbl_1_rodata_FB4[], lbl_1_rodata_FCC[], lbl_1_rodata_FE4[];
extern const char lbl_1_rodata_FFC[], lbl_1_rodata_1010[], lbl_1_rodata_1024[];
extern const char lbl_1_rodata_1038[], lbl_1_rodata_104C[], lbl_1_rodata_1060[];
extern const char lbl_1_rodata_1074[], lbl_1_rodata_1088[], lbl_1_rodata_10A0[];
extern const char lbl_1_rodata_10B8[], lbl_1_rodata_10D0[], lbl_1_rodata_10E8[];
extern const char lbl_1_rodata_1100[], lbl_1_rodata_1118[], lbl_1_rodata_1130[];
extern const char lbl_1_rodata_1148[], lbl_1_rodata_1160[], lbl_1_rodata_1178[];
extern const char lbl_1_rodata_1190[], lbl_1_rodata_11A8[], lbl_1_rodata_11BC[];
extern const char lbl_1_rodata_11D0[], lbl_1_rodata_11E4[], lbl_1_rodata_11F8[];
extern const char lbl_1_rodata_120C[], lbl_1_rodata_1220[], lbl_1_rodata_1234[];
extern const char lbl_1_rodata_124C[], lbl_1_rodata_1264[], lbl_1_rodata_127C[];
extern const char lbl_1_rodata_1294[], lbl_1_rodata_12AC[], lbl_1_rodata_12C4[];
extern const char lbl_1_rodata_12DC[], lbl_1_rodata_12F4[], lbl_1_rodata_130C[];
extern const char lbl_1_rodata_1324[], lbl_1_rodata_133C[], lbl_1_rodata_1354[];
extern const char lbl_1_rodata_1368[], lbl_1_rodata_137C[], lbl_1_rodata_1390[];
extern const char lbl_1_rodata_13A4[], lbl_1_rodata_13B8[], lbl_1_rodata_13CC[];
extern const char lbl_1_rodata_13E0[], lbl_1_rodata_13F8[], lbl_1_rodata_1410[];
extern const char lbl_1_rodata_1428[], lbl_1_rodata_1440[], lbl_1_rodata_1458[];
extern const char lbl_1_rodata_1470[], lbl_1_rodata_1488[], lbl_1_rodata_14A0[];
extern const char lbl_1_rodata_14B8[], lbl_1_rodata_14D0[], lbl_1_rodata_14E8[];
extern const char lbl_1_rodata_1500[], lbl_1_rodata_1514[], lbl_1_rodata_1528[];
extern const char lbl_1_rodata_153C[], lbl_1_rodata_1550[], lbl_1_rodata_1564[];
extern const char lbl_1_rodata_1578[], lbl_1_rodata_158C[], lbl_1_rodata_15A4[];
extern const char lbl_1_rodata_15BC[], lbl_1_rodata_15D4[], lbl_1_rodata_15EC[];
extern const char lbl_1_rodata_1604[], lbl_1_rodata_161C[], lbl_1_rodata_1634[];
extern const char lbl_1_rodata_164C[], lbl_1_rodata_1664[], lbl_1_rodata_167C[];
extern const char lbl_1_rodata_1694[], lbl_1_rodata_16AC[], lbl_1_rodata_16C0[];
extern const char lbl_1_rodata_16D4[], lbl_1_rodata_16E8[], lbl_1_rodata_16FC[];
extern const char lbl_1_rodata_1710[], lbl_1_rodata_1724[], lbl_1_rodata_1738[];
extern const char lbl_1_rodata_1750[], lbl_1_rodata_1768[], lbl_1_rodata_1780[];
extern const char lbl_1_rodata_1798[], lbl_1_rodata_17B0[], lbl_1_rodata_17C8[];
extern const char lbl_1_rodata_17E0[], lbl_1_rodata_17F8[], lbl_1_rodata_1810[];
extern const char lbl_1_rodata_1828[], lbl_1_rodata_1840[], lbl_1_rodata_1858[];
extern const char lbl_1_rodata_186C[], lbl_1_rodata_1880[], lbl_1_rodata_1894[];
extern const char lbl_1_rodata_18A8[], lbl_1_rodata_18BC[], lbl_1_rodata_18D0[];
extern const char lbl_1_rodata_18E4[], lbl_1_rodata_18FC[], lbl_1_rodata_1914[];
extern const char lbl_1_rodata_192C[], lbl_1_rodata_1944[], lbl_1_rodata_195C[];
extern const char lbl_1_rodata_1974[], lbl_1_rodata_198C[], lbl_1_rodata_19A4[];
extern const char lbl_1_rodata_19BC[], lbl_1_rodata_19D4[], lbl_1_rodata_19EC[];
extern const char lbl_1_rodata_1A04[], lbl_1_rodata_1A18[], lbl_1_rodata_1A2C[];
extern const char lbl_1_rodata_1A40[], lbl_1_rodata_1A54[], lbl_1_rodata_1A68[];
extern const char lbl_1_rodata_1A7C[], lbl_1_rodata_1A90[], lbl_1_rodata_1AA8[];
extern const char lbl_1_rodata_1AC0[], lbl_1_rodata_1AD8[], lbl_1_rodata_1AF0[];
extern const char lbl_1_rodata_1B08[], lbl_1_rodata_1B20[], lbl_1_rodata_1B38[];
extern const char lbl_1_rodata_1B50[], lbl_1_rodata_1B68[], lbl_1_rodata_1B80[];
extern const char lbl_1_rodata_1B98[], lbl_1_rodata_1BB0[], lbl_1_rodata_1BC4[];
extern const char lbl_1_rodata_1BD8[], lbl_1_rodata_1BEC[], lbl_1_rodata_1C00[];
extern const char lbl_1_rodata_1C14[], lbl_1_rodata_1C28[], lbl_1_rodata_1C3C[];
extern const char lbl_1_rodata_1C54[], lbl_1_rodata_1C6C[], lbl_1_rodata_1C84[];
extern const char lbl_1_rodata_1C9C[], lbl_1_rodata_1CB4[], lbl_1_rodata_1CCC[];
extern const char lbl_1_rodata_1CE4[], lbl_1_rodata_1CFC[], lbl_1_rodata_1D14[];
extern const char lbl_1_rodata_1D2C[], lbl_1_rodata_1D44[], lbl_1_rodata_1D5C[];
extern const char lbl_1_rodata_1D70[], lbl_1_rodata_1D84[], lbl_1_rodata_1D98[];
extern const char lbl_1_rodata_1DAC[], lbl_1_rodata_1DC0[], lbl_1_rodata_1DD4[];
extern const char lbl_1_rodata_1DE8[], lbl_1_rodata_1E00[], lbl_1_rodata_1E18[];
extern const char lbl_1_rodata_1E30[], lbl_1_rodata_1E48[], lbl_1_rodata_1E60[];
extern const char lbl_1_rodata_1E78[], lbl_1_rodata_1E90[], lbl_1_rodata_1EA8[];
extern const char lbl_1_rodata_1EC0[], lbl_1_rodata_1ED8[], lbl_1_rodata_1EF0[];
extern const char lbl_1_rodata_1F08[], lbl_1_rodata_1F1C[], lbl_1_rodata_1F30[];
extern const char lbl_1_rodata_1F44[], lbl_1_rodata_1F58[], lbl_1_rodata_1F6C[];
extern const char lbl_1_rodata_1F80[], lbl_1_rodata_1F94[], lbl_1_rodata_1FAC[];
extern const char lbl_1_rodata_1FC4[], lbl_1_rodata_1FDC[], lbl_1_rodata_1FF4[];
extern const char lbl_1_rodata_200C[], lbl_1_rodata_2024[], lbl_1_rodata_203C[];
extern const char lbl_1_rodata_2054[], lbl_1_rodata_206C[], lbl_1_rodata_2084[];
extern const char lbl_1_rodata_209C[], lbl_1_rodata_20B4[], lbl_1_rodata_20C8[];
extern const char lbl_1_rodata_20DC[], lbl_1_rodata_20F0[], lbl_1_rodata_2104[];
extern const char lbl_1_rodata_2118[], lbl_1_rodata_212C[], lbl_1_rodata_2140[];
extern const char lbl_1_rodata_2158[], lbl_1_rodata_2170[], lbl_1_rodata_2188[];
extern const char lbl_1_rodata_21A0[], lbl_1_rodata_21B8[], lbl_1_rodata_21D0[];
extern const char lbl_1_rodata_21E8[], lbl_1_rodata_2200[], lbl_1_rodata_2218[];
extern const char lbl_1_rodata_2230[], lbl_1_rodata_2248[], lbl_1_rodata_2260[];
extern const char lbl_1_rodata_2274[], lbl_1_rodata_2288[], lbl_1_rodata_229C[];
extern const char lbl_1_rodata_22B0[], lbl_1_rodata_22C4[], lbl_1_rodata_22D8[];
extern const char lbl_1_rodata_22EC[], lbl_1_rodata_2304[], lbl_1_rodata_231C[];
extern const char lbl_1_rodata_2334[], lbl_1_rodata_234C[], lbl_1_rodata_2364[];
extern const char lbl_1_rodata_237C[], lbl_1_rodata_2394[], lbl_1_rodata_23AC[];
extern const char lbl_1_rodata_23C4[], lbl_1_rodata_23DC[], lbl_1_rodata_23F4[];
extern const char lbl_1_rodata_240C[], lbl_1_rodata_2420[], lbl_1_rodata_2434[];
extern const char lbl_1_rodata_2448[], lbl_1_rodata_245C[], lbl_1_rodata_2470[];
extern const char lbl_1_rodata_2484[], lbl_1_rodata_2498[], lbl_1_rodata_24B0[];
extern const char lbl_1_rodata_24C8[], lbl_1_rodata_24E0[], lbl_1_rodata_24F8[];
extern const char lbl_1_rodata_2510[], lbl_1_rodata_2528[], lbl_1_rodata_2540[];
extern const char lbl_1_rodata_2558[], lbl_1_rodata_2570[], lbl_1_rodata_2588[];
extern const char lbl_1_rodata_25A0[], lbl_1_rodata_25B8[], lbl_1_rodata_25CC[];
extern const char lbl_1_rodata_25E0[], lbl_1_rodata_25F4[], lbl_1_rodata_2608[];
extern const char lbl_1_rodata_261C[], lbl_1_rodata_2630[], lbl_1_rodata_2644[];
extern const char lbl_1_rodata_265C[], lbl_1_rodata_2674[], lbl_1_rodata_268C[];
extern const char lbl_1_rodata_26A4[], lbl_1_rodata_26BC[], lbl_1_rodata_26D4[];
extern const char lbl_1_rodata_26EC[], lbl_1_rodata_2704[], lbl_1_rodata_271C[];
extern const char lbl_1_rodata_2734[], lbl_1_rodata_274C[], lbl_1_rodata_2764[];
extern const char lbl_1_rodata_2778[], lbl_1_rodata_278C[], lbl_1_rodata_27A0[];
extern const char lbl_1_rodata_27B4[], lbl_1_rodata_27C8[], lbl_1_rodata_27DC[];
extern const char lbl_1_rodata_27F0[], lbl_1_rodata_2808[], lbl_1_rodata_2820[];
extern const char lbl_1_rodata_2838[], lbl_1_rodata_2850[], lbl_1_rodata_2868[];
extern const char lbl_1_rodata_2880[], lbl_1_rodata_2898[], lbl_1_rodata_28B0[];
extern const char lbl_1_rodata_28C8[], lbl_1_rodata_28E0[], lbl_1_rodata_28F8[];
extern const char lbl_1_rodata_2910[], lbl_1_rodata_2924[], lbl_1_rodata_2938[];
extern const char lbl_1_rodata_294C[], lbl_1_rodata_2960[], lbl_1_rodata_2974[];
extern const char lbl_1_rodata_2988[], lbl_1_rodata_299C[], lbl_1_rodata_29B4[];
extern const char lbl_1_rodata_29CC[], lbl_1_rodata_29E4[], lbl_1_rodata_29FC[];
extern const char lbl_1_rodata_2A14[], lbl_1_rodata_2A2C[], lbl_1_rodata_2A44[];
extern const char lbl_1_rodata_2A5C[], lbl_1_rodata_2A74[], lbl_1_rodata_2A8C[];
extern const char lbl_1_rodata_2AA4[], lbl_1_rodata_2ABC[], lbl_1_rodata_2AD0[];
extern const char lbl_1_rodata_2AE4[], lbl_1_rodata_2AF8[], lbl_1_rodata_2B0C[];
extern const char lbl_1_rodata_2B20[], lbl_1_rodata_2B34[], lbl_1_rodata_2B48[];
extern const char lbl_1_rodata_2B60[], lbl_1_rodata_2B78[], lbl_1_rodata_2B90[];
extern const char lbl_1_rodata_2BA8[], lbl_1_rodata_2BC0[], lbl_1_rodata_2BD8[];
extern const char lbl_1_rodata_2BF0[], lbl_1_rodata_2C08[], lbl_1_rodata_2C20[];
extern const char lbl_1_rodata_2C38[], lbl_1_rodata_2C50[], lbl_1_rodata_2C68[];
extern const char lbl_1_rodata_2C7C[], lbl_1_rodata_2C90[], lbl_1_rodata_2CA4[];
extern const char lbl_1_rodata_2CB8[], lbl_1_rodata_2CCC[], lbl_1_rodata_2CE0[];
extern const char lbl_1_rodata_2CF4[], lbl_1_rodata_2D0C[], lbl_1_rodata_2D24[];
extern const char lbl_1_rodata_2D3C[], lbl_1_rodata_2D54[], lbl_1_rodata_2D6C[];
extern const char lbl_1_rodata_2D84[], lbl_1_rodata_2D9C[], lbl_1_rodata_2DB4[];
extern const char lbl_1_rodata_2DCC[], lbl_1_rodata_2DE4[], lbl_1_rodata_2DFC[];
extern const char lbl_1_rodata_2E14[], lbl_1_rodata_2E2C[], lbl_1_rodata_2E44[];
extern const char lbl_1_rodata_2E5C[], lbl_1_rodata_2E74[], lbl_1_rodata_2E88[];
extern const char lbl_1_rodata_2E9C[], lbl_1_rodata_2EB0[], lbl_1_rodata_2EC4[];
extern const char lbl_1_rodata_2ED8[], lbl_1_rodata_2EEC[], lbl_1_rodata_2F00[];
extern const char lbl_1_rodata_2F18[], lbl_1_rodata_2F30[], lbl_1_rodata_2F48[];
extern const char lbl_1_rodata_2F60[], lbl_1_rodata_2F78[], lbl_1_rodata_2F90[];
extern const char lbl_1_rodata_2FA8[], lbl_1_rodata_2FC0[], lbl_1_rodata_2FD8[];
extern const char lbl_1_rodata_2FF0[], lbl_1_rodata_3008[], lbl_1_rodata_3020[];
extern const char lbl_1_rodata_3038[], lbl_1_rodata_3050[], lbl_1_rodata_3068[];
extern const char lbl_1_rodata_3080[], lbl_1_rodata_3094[], lbl_1_rodata_30A8[];
extern const char lbl_1_rodata_30BC[], lbl_1_rodata_30D0[], lbl_1_rodata_30E4[];
extern const char lbl_1_rodata_30F8[], lbl_1_rodata_310C[], lbl_1_rodata_3124[];
extern const char lbl_1_rodata_313C[], lbl_1_rodata_3154[], lbl_1_rodata_316C[];
extern const char lbl_1_rodata_3184[], lbl_1_rodata_319C[], lbl_1_rodata_31B4[];
extern const char lbl_1_rodata_31CC[], lbl_1_rodata_31E4[], lbl_1_rodata_31FC[];
extern const char lbl_1_rodata_3214[], lbl_1_rodata_322C[], lbl_1_rodata_3240[];
extern const char lbl_1_rodata_3254[], lbl_1_rodata_3268[], lbl_1_rodata_327C[];
extern const char lbl_1_rodata_3290[], lbl_1_rodata_32A4[], lbl_1_rodata_32B8[];
extern const char lbl_1_rodata_32D0[], lbl_1_rodata_32E8[], lbl_1_rodata_3300[];
extern const char lbl_1_rodata_3318[], lbl_1_rodata_3330[], lbl_1_rodata_3348[];
extern const char lbl_1_rodata_3360[], lbl_1_rodata_3378[], lbl_1_rodata_3390[];
extern const char lbl_1_rodata_33A8[], lbl_1_rodata_33C0[], lbl_1_rodata_33D8[];
extern const char lbl_1_rodata_33F0[], lbl_1_rodata_3408[], lbl_1_rodata_3420[];
extern const char lbl_1_rodata_3438[], lbl_1_rodata_3450[], lbl_1_rodata_3468[];
extern const char lbl_1_rodata_3480[], lbl_1_rodata_3498[], lbl_1_rodata_34AC[];
extern const char lbl_1_rodata_34C0[], lbl_1_rodata_34D4[], lbl_1_rodata_34E8[];
extern const char lbl_1_rodata_34FC[], lbl_1_rodata_3510[], lbl_1_rodata_3524[];
extern const char lbl_1_rodata_353C[], lbl_1_rodata_3554[], lbl_1_rodata_356C[];
extern const char lbl_1_rodata_3584[], lbl_1_rodata_359C[], lbl_1_rodata_35B4[];
extern const char lbl_1_rodata_35CC[], lbl_1_rodata_35E4[], lbl_1_rodata_35FC[];
extern const char lbl_1_rodata_3614[], lbl_1_rodata_362C[], lbl_1_rodata_3644[];
extern const char lbl_1_rodata_365C[], lbl_1_rodata_3674[], lbl_1_rodata_368C[];
extern const char lbl_1_rodata_36A4[], lbl_1_rodata_36BC[], lbl_1_rodata_36D4[];
extern const char lbl_1_rodata_36E8[], lbl_1_rodata_36FC[], lbl_1_rodata_3710[];
extern const char lbl_1_rodata_3724[], lbl_1_rodata_3738[], lbl_1_rodata_374C[];
extern const char lbl_1_rodata_3760[], lbl_1_rodata_3778[], lbl_1_rodata_3790[];
extern const char lbl_1_rodata_37A8[], lbl_1_rodata_37C0[], lbl_1_rodata_37D8[];
extern const char lbl_1_rodata_37F0[], lbl_1_rodata_3808[], lbl_1_rodata_3820[];
extern const char lbl_1_rodata_3838[], lbl_1_rodata_3850[], lbl_1_rodata_3868[];
extern const char lbl_1_rodata_3880[], lbl_1_rodata_3894[], lbl_1_rodata_38A8[];
extern const char lbl_1_rodata_38BC[], lbl_1_rodata_38D0[], lbl_1_rodata_38E4[];
extern const char lbl_1_rodata_38F8[], lbl_1_rodata_390C[], lbl_1_rodata_3924[];
extern const char lbl_1_rodata_393C[], lbl_1_rodata_3954[], lbl_1_rodata_396C[];
extern const char lbl_1_rodata_3984[], lbl_1_rodata_399C[], lbl_1_rodata_39B4[];
extern const char lbl_1_rodata_39CC[], lbl_1_rodata_39E4[], lbl_1_rodata_39FC[];
extern const char lbl_1_rodata_3A14[], lbl_1_rodata_3A2C[], lbl_1_rodata_3A40[];
extern const char lbl_1_rodata_3A54[], lbl_1_rodata_3A68[], lbl_1_rodata_3A7C[];
extern const char lbl_1_rodata_3A90[], lbl_1_rodata_3AA4[], lbl_1_rodata_3AB8[];
extern const char lbl_1_rodata_3AD0[], lbl_1_rodata_3AE8[], lbl_1_rodata_3B00[];
extern const char lbl_1_rodata_3B18[], lbl_1_rodata_3B30[], lbl_1_rodata_3B48[];
extern const char lbl_1_rodata_3B60[], lbl_1_rodata_3B78[], lbl_1_rodata_3B90[];
extern const char lbl_1_rodata_3BA8[], lbl_1_rodata_3BC0[], lbl_1_rodata_3BD8[];
extern const char lbl_1_rodata_3BEC[], lbl_1_rodata_3C00[], lbl_1_rodata_3C14[];
extern const char lbl_1_rodata_3C28[], lbl_1_rodata_3C3C[], lbl_1_rodata_3C50[];
extern const char lbl_1_rodata_3C64[], lbl_1_rodata_3C7C[], lbl_1_rodata_3C94[];
extern const char lbl_1_rodata_3CAC[], lbl_1_rodata_3CC4[], lbl_1_rodata_3CDC[];
extern const char lbl_1_rodata_3CF4[], lbl_1_rodata_3D0C[], lbl_1_rodata_3D24[];
extern const char lbl_1_rodata_3D3C[], lbl_1_rodata_3D54[], lbl_1_rodata_3D6C[];
extern const char lbl_1_rodata_3D84[], lbl_1_rodata_3D98[], lbl_1_rodata_3DAC[];
extern const char lbl_1_rodata_3DC0[], lbl_1_rodata_3DD4[], lbl_1_rodata_3DE8[];
extern const char lbl_1_rodata_3DFC[], lbl_1_rodata_3E10[], lbl_1_rodata_3E28[];
extern const char lbl_1_rodata_3E40[], lbl_1_rodata_3E58[], lbl_1_rodata_3E70[];
extern const char lbl_1_rodata_3E88[], lbl_1_rodata_3EA0[], lbl_1_rodata_3EB8[];
extern const char lbl_1_rodata_3ED0[], lbl_1_rodata_3EE8[], lbl_1_rodata_3F00[];
extern const char lbl_1_rodata_3F18[], lbl_1_rodata_3F30[], lbl_1_rodata_3F48[];
extern const char lbl_1_rodata_3F60[], lbl_1_rodata_3F78[], lbl_1_rodata_3F90[];
extern const char lbl_1_rodata_3FA8[], lbl_1_rodata_3FC0[], lbl_1_rodata_3FD8[];
extern const char lbl_1_rodata_3FF0[], lbl_1_rodata_4008[], lbl_1_rodata_4020[];
extern const char lbl_1_rodata_4038[], lbl_1_rodata_4050[], lbl_1_rodata_4064[];
extern const char lbl_1_rodata_4078[], lbl_1_rodata_408C[], lbl_1_rodata_40A0[];
extern const char lbl_1_rodata_40B4[], lbl_1_rodata_40C8[], lbl_1_rodata_40DC[];
extern const char lbl_1_rodata_40F4[], lbl_1_rodata_410C[], lbl_1_rodata_4124[];
extern const char lbl_1_rodata_413C[], lbl_1_rodata_4154[], lbl_1_rodata_416C[];
extern const char lbl_1_rodata_4184[], lbl_1_rodata_419C[], lbl_1_rodata_41B4[];
extern const char lbl_1_rodata_41CC[], lbl_1_rodata_41E4[], lbl_1_rodata_41FC[];
extern const char lbl_1_rodata_4214[], lbl_1_rodata_422C[], lbl_1_rodata_4244[];
extern const char lbl_1_rodata_425C[], lbl_1_rodata_4274[], lbl_1_rodata_428C[];
extern const char lbl_1_rodata_42A4[], lbl_1_rodata_42BC[], lbl_1_rodata_42D4[];
extern const char lbl_1_rodata_42EC[], lbl_1_rodata_4304[], lbl_1_rodata_431C[];
extern const char lbl_1_rodata_4334[], lbl_1_rodata_434C[], lbl_1_rodata_4364[];
extern const char lbl_1_rodata_437C[], lbl_1_rodata_4394[], lbl_1_rodata_43AC[];
extern const char lbl_1_rodata_43C4[], lbl_1_rodata_43DC[], lbl_1_rodata_43F4[];
extern const char lbl_1_rodata_440C[], lbl_1_rodata_4424[], lbl_1_rodata_443C[];
extern const char lbl_1_rodata_4454[], lbl_1_rodata_446C[], lbl_1_rodata_4484[];
extern const char lbl_1_rodata_449C[], lbl_1_rodata_44B4[], lbl_1_rodata_44CC[];
extern const char lbl_1_rodata_44E4[], lbl_1_rodata_44FC[], lbl_1_rodata_4514[];
extern const char lbl_1_rodata_452C[], lbl_1_rodata_4544[], lbl_1_rodata_455C[];
extern const char lbl_1_rodata_4574[], lbl_1_rodata_458C[], lbl_1_rodata_45A4[];
extern const char lbl_1_rodata_45BC[], lbl_1_rodata_45D4[], lbl_1_rodata_45EC[];
extern const char lbl_1_rodata_4604[], lbl_1_rodata_461C[], lbl_1_rodata_4634[];
extern const char lbl_1_rodata_464C[], lbl_1_rodata_4664[], lbl_1_rodata_467C[];
extern const char lbl_1_rodata_4694[], lbl_1_rodata_46AC[], lbl_1_rodata_46C4[];
extern const char lbl_1_rodata_46DC[], lbl_1_rodata_46F4[], lbl_1_rodata_470C[];
extern const char lbl_1_rodata_4724[], lbl_1_rodata_473C[], lbl_1_rodata_4754[];
extern const char lbl_1_rodata_476C[], lbl_1_rodata_4784[], lbl_1_rodata_479C[];
extern const char lbl_1_rodata_47B4[], lbl_1_rodata_47CC[], lbl_1_rodata_47E4[];
extern const char lbl_1_rodata_47FC[], lbl_1_rodata_4814[], lbl_1_rodata_482C[];
extern const char lbl_1_rodata_4844[], lbl_1_rodata_485C[], lbl_1_rodata_4874[];
extern const char lbl_1_rodata_488C[], lbl_1_rodata_48A4[], lbl_1_rodata_48BC[];
extern const char lbl_1_rodata_48D4[], lbl_1_rodata_48EC[], lbl_1_rodata_4904[];
extern const char lbl_1_rodata_491C[], lbl_1_rodata_4934[], lbl_1_rodata_494C[];
extern const char lbl_1_rodata_4964[], lbl_1_rodata_497C[], lbl_1_rodata_4994[];
extern const char lbl_1_rodata_49AC[], lbl_1_rodata_49C4[], lbl_1_rodata_49DC[];
extern const char lbl_1_rodata_49F4[], lbl_1_rodata_4A0C[], lbl_1_rodata_4A24[];
extern const char lbl_1_rodata_4A3C[], lbl_1_rodata_4A54[], lbl_1_rodata_4A6C[];
extern const char lbl_1_rodata_4A84[], lbl_1_rodata_4A9C[], lbl_1_rodata_4AB4[];
extern const char lbl_1_rodata_4ACC[], lbl_1_rodata_4AE4[], lbl_1_rodata_4AFC[];
extern const char lbl_1_rodata_4B14[], lbl_1_rodata_4B2C[], lbl_1_rodata_4B44[];
extern const char lbl_1_rodata_4B5C[], lbl_1_rodata_4B74[], lbl_1_rodata_4B8C[];
extern const char lbl_1_rodata_4BA4[], lbl_1_rodata_4BBC[], lbl_1_rodata_4BD4[];
extern const char lbl_1_rodata_4BEC[], lbl_1_rodata_4C04[], lbl_1_rodata_4C1C[];
extern const char lbl_1_rodata_4C34[], lbl_1_rodata_4C4C[], lbl_1_rodata_4C64[];
extern const char lbl_1_rodata_4C7C[], lbl_1_rodata_4C94[], lbl_1_rodata_4CAC[];
extern const char lbl_1_rodata_4CC4[], lbl_1_rodata_4CDC[], lbl_1_rodata_4CF4[];
extern const char lbl_1_rodata_4D0C[], lbl_1_rodata_4D24[], lbl_1_rodata_4D3C[];
extern const char lbl_1_rodata_4D54[], lbl_1_rodata_4D6C[], lbl_1_rodata_4D84[];
extern const char lbl_1_rodata_4D9C[], lbl_1_rodata_4DB4[], lbl_1_rodata_4DCC[];
extern const char lbl_1_rodata_4DE4[], lbl_1_rodata_4DFC[], lbl_1_rodata_4E14[];
extern const char lbl_1_rodata_4E2C[], lbl_1_rodata_4E44[], lbl_1_rodata_4E5C[];
extern const char lbl_1_rodata_4E74[], lbl_1_rodata_4E8C[], lbl_1_rodata_4EA4[];
extern const char lbl_1_rodata_4EBC[], lbl_1_rodata_4ED4[], lbl_1_rodata_4EEC[];
extern const char lbl_1_rodata_4F04[], lbl_1_rodata_4F1C[], lbl_1_rodata_4F34[];
extern const char lbl_1_rodata_4F4C[], lbl_1_rodata_4F64[], lbl_1_rodata_4F7C[];
extern const char lbl_1_rodata_4F94[], lbl_1_rodata_4FAC[], lbl_1_rodata_4FC4[];
extern const char lbl_1_rodata_4FDC[], lbl_1_rodata_4FF4[], lbl_1_rodata_500C[];
extern const char lbl_1_rodata_5024[], lbl_1_rodata_503C[], lbl_1_rodata_5054[];
extern const char lbl_1_rodata_506C[], lbl_1_rodata_5084[], lbl_1_rodata_509C[];
extern const char lbl_1_rodata_50B4[], lbl_1_rodata_50CC[], lbl_1_rodata_50E4[];
extern const char lbl_1_rodata_50FC[], lbl_1_rodata_5114[], lbl_1_rodata_512C[];
extern const char lbl_1_rodata_5144[], lbl_1_rodata_515C[], lbl_1_rodata_5174[];
extern const char lbl_1_rodata_518C[], lbl_1_rodata_51A4[], lbl_1_rodata_51BC[];
extern const char lbl_1_rodata_51D4[], lbl_1_rodata_51EC[], lbl_1_rodata_5204[];
extern const char lbl_1_rodata_521C[], lbl_1_rodata_5234[], lbl_1_rodata_524C[];
extern const char lbl_1_rodata_5264[], lbl_1_rodata_527C[], lbl_1_rodata_5294[];
extern const char lbl_1_rodata_52AC[], lbl_1_rodata_52C4[], lbl_1_rodata_52DC[];
extern const char lbl_1_rodata_52F4[], lbl_1_rodata_530C[], lbl_1_rodata_5324[];
extern const char lbl_1_rodata_533C[], lbl_1_rodata_5354[], lbl_1_rodata_536C[];
extern const char lbl_1_rodata_5384[], lbl_1_rodata_539C[], lbl_1_rodata_53B4[];
extern const char lbl_1_rodata_53CC[], lbl_1_rodata_53E4[], lbl_1_rodata_53FC[];
extern const char lbl_1_rodata_5414[], lbl_1_rodata_542C[], lbl_1_rodata_5444[];
extern const char lbl_1_rodata_545C[], lbl_1_rodata_5474[], lbl_1_rodata_548C[];
extern const char lbl_1_rodata_54A4[], lbl_1_rodata_54BC[], lbl_1_rodata_54D4[];
extern const char lbl_1_rodata_54EC[], lbl_1_rodata_5504[], lbl_1_rodata_551C[];
extern const char lbl_1_rodata_5534[], lbl_1_rodata_554C[], lbl_1_rodata_5564[];
extern const char lbl_1_rodata_557C[], lbl_1_rodata_5594[], lbl_1_rodata_55AC[];
extern const char lbl_1_rodata_55C4[], lbl_1_rodata_55DC[], lbl_1_rodata_55F4[];
extern const char lbl_1_rodata_560C[], lbl_1_rodata_5624[], lbl_1_rodata_563C[];
extern const char lbl_1_rodata_5654[], lbl_1_rodata_566C[], lbl_1_rodata_5684[];
extern const char lbl_1_rodata_569C[], lbl_1_rodata_56B4[], lbl_1_rodata_56CC[];
extern const char lbl_1_rodata_56E4[], lbl_1_rodata_56FC[], lbl_1_rodata_5714[];
extern const char lbl_1_rodata_572C[], lbl_1_rodata_5744[], lbl_1_rodata_575C[];
extern const char lbl_1_rodata_5774[], lbl_1_rodata_578C[], lbl_1_rodata_57A4[];
extern const char lbl_1_rodata_57BC[], lbl_1_rodata_57D4[], lbl_1_rodata_57EC[];
extern const char lbl_1_rodata_5804[], lbl_1_rodata_581C[], lbl_1_rodata_5834[];
extern const char lbl_1_rodata_584C[], lbl_1_rodata_5864[], lbl_1_rodata_587C[];
extern const char lbl_1_rodata_5894[], lbl_1_rodata_58AC[], lbl_1_rodata_58C4[];
extern const char lbl_1_rodata_58DC[], lbl_1_rodata_58F4[], lbl_1_rodata_590C[];
extern const char lbl_1_rodata_5924[], lbl_1_rodata_593C[], lbl_1_rodata_5954[];
extern const char lbl_1_rodata_596C[], lbl_1_rodata_5984[], lbl_1_rodata_599C[];
extern const char lbl_1_rodata_59B4[], lbl_1_rodata_59CC[], lbl_1_rodata_59E4[];
extern const char lbl_1_rodata_59FC[], lbl_1_rodata_5A14[], lbl_1_rodata_5A2C[];
extern const char lbl_1_rodata_5A44[], lbl_1_rodata_5A5C[], lbl_1_rodata_5A74[];
extern const char lbl_1_rodata_5A8C[], lbl_1_rodata_5AA4[], lbl_1_rodata_5ABC[];
extern const char lbl_1_rodata_5AD4[], lbl_1_rodata_5AEC[], lbl_1_rodata_5B04[];
extern const char lbl_1_rodata_5B1C[], lbl_1_rodata_5B34[], lbl_1_rodata_5B4C[];
extern const char lbl_1_rodata_5B64[], lbl_1_rodata_5B7C[], lbl_1_rodata_5B94[];
extern const char lbl_1_rodata_5BAC[], lbl_1_rodata_5BC4[], lbl_1_rodata_5BDC[];
extern const char lbl_1_rodata_5BF4[], lbl_1_rodata_5C0C[], lbl_1_rodata_5C24[];
extern const char lbl_1_rodata_5C3C[], lbl_1_rodata_5C54[], lbl_1_rodata_5C6C[];
extern const char lbl_1_rodata_5C84[], lbl_1_rodata_5C9C[], lbl_1_rodata_5CB4[];
extern const char lbl_1_rodata_5CCC[], lbl_1_rodata_5CE4[], lbl_1_rodata_5CFC[];
extern const char lbl_1_rodata_5D14[], lbl_1_rodata_5D2C[], lbl_1_rodata_5D44[];
extern const char lbl_1_rodata_5D5C[], lbl_1_rodata_5D74[], lbl_1_rodata_5D8C[];
extern const char lbl_1_rodata_5DA4[], lbl_1_rodata_5DBC[], lbl_1_rodata_5DD4[];
extern const char lbl_1_rodata_5DEC[], lbl_1_rodata_5E04[], lbl_1_rodata_5E1C[];
extern const char lbl_1_rodata_5E34[], lbl_1_rodata_5E4C[], lbl_1_rodata_5E64[];
extern const char lbl_1_rodata_5E7C[], lbl_1_rodata_5E94[], lbl_1_rodata_5EAC[];
extern const char lbl_1_rodata_5EC4[], lbl_1_rodata_5EDC[], lbl_1_rodata_5EF4[];
extern const char lbl_1_rodata_5F0C[], lbl_1_rodata_5F24[], lbl_1_rodata_5F3C[];
extern const char lbl_1_rodata_5F54[], lbl_1_rodata_5F6C[], lbl_1_rodata_5F84[];
extern const char lbl_1_rodata_5F9C[], lbl_1_rodata_5FB4[], lbl_1_rodata_5FCC[];
extern const char lbl_1_rodata_5FE4[], lbl_1_rodata_5FFC[], lbl_1_rodata_6014[];
extern const char lbl_1_rodata_602C[], lbl_1_rodata_6044[], lbl_1_rodata_605C[];
extern const char lbl_1_rodata_6074[], lbl_1_rodata_608C[], lbl_1_rodata_60A4[];
extern const char lbl_1_rodata_60BC[], lbl_1_rodata_60D4[], lbl_1_rodata_60EC[];
extern const char lbl_1_rodata_6104[], lbl_1_rodata_611C[], lbl_1_rodata_6134[];
extern const char lbl_1_rodata_614C[], lbl_1_rodata_6164[], lbl_1_rodata_617C[];
extern const char lbl_1_rodata_6194[], lbl_1_rodata_61AC[], lbl_1_rodata_61C4[];
extern const char lbl_1_rodata_61DC[], lbl_1_rodata_61F4[], lbl_1_rodata_620C[];
extern const char lbl_1_rodata_6224[], lbl_1_rodata_623C[], lbl_1_rodata_6254[];
extern const char lbl_1_rodata_626C[], lbl_1_rodata_6284[], lbl_1_rodata_629C[];
extern const char lbl_1_rodata_62B4[], lbl_1_rodata_62CC[], lbl_1_rodata_62E4[];
extern const char lbl_1_rodata_62FC[], lbl_1_rodata_6314[], lbl_1_rodata_632C[];
extern const char lbl_1_rodata_6344[], lbl_1_rodata_635C[], lbl_1_rodata_6374[];
extern const char lbl_1_rodata_638C[], lbl_1_rodata_63A4[], lbl_1_rodata_63BC[];
extern const char lbl_1_rodata_63D4[], lbl_1_rodata_63EC[], lbl_1_rodata_6404[];
extern const char lbl_1_rodata_641C[], lbl_1_rodata_6434[], lbl_1_rodata_644C[];
extern const char lbl_1_rodata_6464[], lbl_1_rodata_647C[], lbl_1_rodata_6494[];
extern const char lbl_1_rodata_64AC[], lbl_1_rodata_64C4[], lbl_1_rodata_64DC[];
extern const char lbl_1_rodata_64F4[], lbl_1_rodata_650C[], lbl_1_rodata_6524[];
extern const char lbl_1_rodata_653C[], lbl_1_rodata_6554[], lbl_1_rodata_656C[];
extern const char lbl_1_rodata_6584[], lbl_1_rodata_659C[], lbl_1_rodata_65B4[];
extern const char lbl_1_rodata_65CC[], lbl_1_rodata_65E4[], lbl_1_rodata_65FC[];
extern const char lbl_1_rodata_6614[], lbl_1_rodata_662C[], lbl_1_rodata_6644[];
extern const char lbl_1_rodata_665C[], lbl_1_rodata_6674[], lbl_1_rodata_668C[];
extern const char lbl_1_rodata_66A4[], lbl_1_rodata_66BC[], lbl_1_rodata_66D4[];
extern const char lbl_1_rodata_66EC[], lbl_1_rodata_6704[], lbl_1_rodata_671C[];
extern const char lbl_1_rodata_6734[], lbl_1_rodata_674C[], lbl_1_rodata_6764[];
extern const char lbl_1_rodata_677C[], lbl_1_rodata_6794[], lbl_1_rodata_67AC[];
extern const char lbl_1_rodata_67C4[], lbl_1_rodata_67DC[], lbl_1_rodata_67F4[];
extern const char lbl_1_rodata_680C[], lbl_1_rodata_6824[], lbl_1_rodata_683C[];
extern const char lbl_1_rodata_6854[], lbl_1_rodata_686C[], lbl_1_rodata_6884[];
extern const char lbl_1_rodata_689C[], lbl_1_rodata_68B4[], lbl_1_rodata_68CC[];
extern const char lbl_1_rodata_68E4[], lbl_1_rodata_68FC[], lbl_1_rodata_6914[];
extern const char lbl_1_rodata_692C[], lbl_1_rodata_6944[], lbl_1_rodata_695C[];
extern const char lbl_1_rodata_6974[], lbl_1_rodata_698C[], lbl_1_rodata_69A4[];
extern const char lbl_1_rodata_69BC[], lbl_1_rodata_69D4[], lbl_1_rodata_69EC[];
extern const char lbl_1_rodata_6A04[], lbl_1_rodata_6A1C[], lbl_1_rodata_6A34[];
extern const char lbl_1_rodata_6A4C[], lbl_1_rodata_6A64[], lbl_1_rodata_6A7C[];
extern const char lbl_1_rodata_6A94[], lbl_1_rodata_6AAC[], lbl_1_rodata_6AC4[];
extern const char lbl_1_rodata_6ADC[], lbl_1_rodata_6AF4[], lbl_1_rodata_6B0C[];
extern const char lbl_1_rodata_6B24[], lbl_1_rodata_6B3C[], lbl_1_rodata_6B54[];
extern const char lbl_1_rodata_6B6C[], lbl_1_rodata_6B84[], lbl_1_rodata_6B9C[];
extern const char lbl_1_rodata_6BB4[], lbl_1_rodata_6BCC[], lbl_1_rodata_6BE4[];
extern const char lbl_1_rodata_6BFC[], lbl_1_rodata_6C14[], lbl_1_rodata_6C2C[];
extern const char lbl_1_rodata_6C44[], lbl_1_rodata_6C5C[], lbl_1_rodata_6C74[];
extern const char lbl_1_rodata_6C8C[], lbl_1_rodata_6CA4[], lbl_1_rodata_6CBC[];
extern const char lbl_1_rodata_6CD4[], lbl_1_rodata_6CEC[], lbl_1_rodata_6D04[];
extern const char lbl_1_rodata_6D1C[], lbl_1_rodata_6D34[], lbl_1_rodata_6D4C[];
extern const char lbl_1_rodata_6D64[], lbl_1_rodata_6D7C[], lbl_1_rodata_6D94[];
extern const char lbl_1_rodata_6DAC[], lbl_1_rodata_6DC4[], lbl_1_rodata_6DDC[];
extern const char lbl_1_rodata_6DF4[], lbl_1_rodata_6E0C[], lbl_1_rodata_6E24[];
extern const char lbl_1_rodata_6E3C[], lbl_1_rodata_6E54[], lbl_1_rodata_6E6C[];
extern const char lbl_1_rodata_6E84[], lbl_1_rodata_6E9C[], lbl_1_rodata_6EB4[];
extern const char lbl_1_rodata_6ECC[], lbl_1_rodata_6EE4[], lbl_1_rodata_6EFC[];
extern const char lbl_1_rodata_6F14[], lbl_1_rodata_6F2C[], lbl_1_rodata_6F44[];
extern const char lbl_1_rodata_6F5C[], lbl_1_rodata_6F74[], lbl_1_rodata_6F8C[];
extern const char lbl_1_rodata_6FA4[], lbl_1_rodata_6FBC[], lbl_1_rodata_6FD4[];
extern const char lbl_1_rodata_6FEC[], lbl_1_rodata_7004[], lbl_1_rodata_701C[];
extern const char lbl_1_rodata_7034[], lbl_1_rodata_704C[], lbl_1_rodata_7064[];
extern const char lbl_1_rodata_707C[], lbl_1_rodata_7094[], lbl_1_rodata_70AC[];
extern const char lbl_1_rodata_70C4[], lbl_1_rodata_70DC[], lbl_1_rodata_70F4[];
extern const char lbl_1_rodata_710C[], lbl_1_rodata_7124[], lbl_1_rodata_713C[];
extern const char lbl_1_rodata_7154[], lbl_1_rodata_716C[], lbl_1_rodata_7184[];
extern const char lbl_1_rodata_719C[], lbl_1_rodata_71B4[], lbl_1_rodata_71CC[];
extern const char lbl_1_rodata_71E4[], lbl_1_rodata_71FC[], lbl_1_rodata_7214[];
extern const char lbl_1_rodata_722C[], lbl_1_rodata_7244[], lbl_1_rodata_725C[];
extern const char lbl_1_rodata_7274[], lbl_1_rodata_728C[], lbl_1_rodata_72A4[];

ChallengePreviewFiles lbl_1_data_2398 = {
    {
        { /* Bank 0 */
            { /* Character 0 */
                { lbl_1_rodata_91C, 0x4001E0CC, 0, 0x00012DE4 }, /* char/nin00/model0.dat */
                { lbl_1_rodata_934, 0x4000D740, 0, 0x00009230 }, /* char/nin00/model1.dat */
                { lbl_1_rodata_94C, 0x400EA74C, 0, 0x0008FEF4 }, /* char/nin00/motb.dat */
                { lbl_1_rodata_960, 0x400696D4, 0, 0x00040DAC }, /* char/nin00/motr.dat */
                { lbl_1_rodata_974, 0x400ECCFC, 0, 0x000892A8 }, /* char/nin00/motf.dat */
                { lbl_1_rodata_988, 0x4009DD04, 0, 0x000656A0 }, /* char/nin00/motp.dat */
                { lbl_1_rodata_99C, 0x4000FC7C, 0, 0x000087A0 }, /* char/nin00/motc.dat */
                { lbl_1_rodata_9B0, 0x400C2230, 0, 0x00072BB4 }, /* char/nin00/mote.dat */
                { lbl_1_rodata_9C4, 0x40060268, 0, 0x00039908 }, /* char/nin00/moto.dat */
                { lbl_1_rodata_9D8, 0x4008D6F4, 0, 0x00053DF0 }, /* char/nin00/motbs.dat */
                { lbl_1_rodata_9F0, 0x400BADCC, 0, 0x000704B4 }, /* char/nin00/motbt.dat */
                { lbl_1_rodata_A08, 0x40041A00, 0, 0x00027948 }, /* char/nin00/motrt.dat */
                { lbl_1_rodata_A20, 0x4001BC38, 0, 0x0000E598 }, /* char/nin00/motrm.dat */
                { lbl_1_rodata_A38, 0x40093038, 0, 0x00051784 }, /* char/nin00/motfm.dat */
                { lbl_1_rodata_A50, 0x40008818, 0, 0x000020E4 }, /* char/nin00/motrtoy.dat */
                { lbl_1_rodata_A68, 0x4002CAC0, 0, 0x00018C18 }, /* char/nin00/motes.dat */
                { lbl_1_rodata_A80, 0x4008BA3C, 0, 0x0004FE44 }, /* char/nin00/motem.dat */
                { lbl_1_rodata_A98, 0x400301D4, 0, 0x0001C0F0 }, /* char/nin00/motec.dat */
                { lbl_1_rodata_AB0, 0x400828E4, 0, 0x00053C38 }, /* char/nin00/motpm.dat */
            },
            { /* Character 1 */
                { lbl_1_rodata_AC8, 0x40025734, 0, 0x0001803C }, /* char/nin01/model0.dat */
                { lbl_1_rodata_AE0, 0x40010340, 0, 0x0000B790 }, /* char/nin01/model1.dat */
                { lbl_1_rodata_AF8, 0x40100160, 0, 0x0009D384 }, /* char/nin01/motb.dat */
                { lbl_1_rodata_B0C, 0x40069784, 0, 0x000409A8 }, /* char/nin01/motr.dat */
                { lbl_1_rodata_B20, 0x400E8B28, 0, 0x00087AB4 }, /* char/nin01/motf.dat */
                { lbl_1_rodata_B34, 0x40089BBC, 0, 0x000566C8 }, /* char/nin01/motp.dat */
                { lbl_1_rodata_B48, 0x4000FC7C, 0, 0x00008570 }, /* char/nin01/motc.dat */
                { lbl_1_rodata_B5C, 0x400B302C, 0, 0x00066244 }, /* char/nin01/mote.dat */
                { lbl_1_rodata_B70, 0x400336E0, 0, 0x0001FB54 }, /* char/nin01/moto.dat */
                { lbl_1_rodata_B84, 0x4009DA84, 0, 0x0005D858 }, /* char/nin01/motbs.dat */
                { lbl_1_rodata_B9C, 0x400C460C, 0, 0x000767C0 }, /* char/nin01/motbt.dat */
                { lbl_1_rodata_BB4, 0x40042F70, 0, 0x00028638 }, /* char/nin01/motrt.dat */
                { lbl_1_rodata_BCC, 0x400204E8, 0, 0x00011D9C }, /* char/nin01/motrm.dat */
                { lbl_1_rodata_BE4, 0x4008CF48, 0, 0x0004E724 }, /* char/nin01/motfm.dat */
                { lbl_1_rodata_BFC, 0x40008818, 0, 0x000020E4 }, /* char/nin01/motrtoy.dat */
                { lbl_1_rodata_C14, 0x40027438, 0, 0x00014B1C }, /* char/nin01/motes.dat */
                { lbl_1_rodata_C2C, 0x400863B4, 0, 0x0004C15C }, /* char/nin01/motem.dat */
                { lbl_1_rodata_C44, 0x400277A8, 0, 0x00014E10 }, /* char/nin01/motec.dat */
                { lbl_1_rodata_C5C, 0x4007AFC0, 0, 0x0004C7B8 }, /* char/nin01/motpm.dat */
            },
            { /* Character 2 */
                { lbl_1_rodata_C74, 0x4001D3B8, 0, 0x00015034 }, /* char/nin02/model0.dat */
                { lbl_1_rodata_C8C, 0x4000EDE0, 0, 0x0000AD10 }, /* char/nin02/model1.dat */
                { lbl_1_rodata_CA4, 0x400F472C, 0, 0x00095260 }, /* char/nin02/motb.dat */
                { lbl_1_rodata_CB8, 0x40069908, 0, 0x0003F9B0 }, /* char/nin02/motr.dat */
                { lbl_1_rodata_CCC, 0x400E570C, 0, 0x000879FC }, /* char/nin02/motf.dat */
                { lbl_1_rodata_CE0, 0x40096B74, 0, 0x0005E200 }, /* char/nin02/motp.dat */
                { lbl_1_rodata_CF4, 0x4000FF1C, 0, 0x0000882C }, /* char/nin02/motc.dat */
                { lbl_1_rodata_D08, 0x4009C3E8, 0, 0x0005DC00 }, /* char/nin02/mote.dat */
                { lbl_1_rodata_D1C, 0x40033688, 0, 0x0001FBB8 }, /* char/nin02/moto.dat */
                { lbl_1_rodata_D30, 0x4009347C, 0, 0x000558C8 }, /* char/nin02/motbs.dat */
                { lbl_1_rodata_D48, 0x400C845C, 0, 0x0007A080 }, /* char/nin02/motbt.dat */
                { lbl_1_rodata_D60, 0x4004A9F0, 0, 0x0002BACC }, /* char/nin02/motrt.dat */
                { lbl_1_rodata_D78, 0x40021EB4, 0, 0x000118F0 }, /* char/nin02/motrm.dat */
                { lbl_1_rodata_D90, 0x40082C64, 0, 0x000484F4 }, /* char/nin02/motfm.dat */
                { lbl_1_rodata_DA8, 0x40008818, 0, 0x000020E4 }, /* char/nin02/motrtoy.dat */
                { lbl_1_rodata_DC0, 0x400237BC, 0, 0x00013898 }, /* char/nin02/motes.dat */
                { lbl_1_rodata_DD8, 0x40062D70, 0, 0x000373DC }, /* char/nin02/motem.dat */
                { lbl_1_rodata_DF0, 0x40032BD8, 0, 0x00020010 }, /* char/nin02/motec.dat */
                { lbl_1_rodata_E08, 0x40078EE0, 0, 0x00049DD4 }, /* char/nin02/motpm.dat */
            },
            { /* Character 3 */
                { lbl_1_rodata_E20, 0x40021A44, 0, 0x00015E08 }, /* char/nin03/model0.dat */
                { lbl_1_rodata_E38, 0x40013E80, 0, 0x0000C09C }, /* char/nin03/model1.dat */
                { lbl_1_rodata_E50, 0x40111BC8, 0, 0x000AE460 }, /* char/nin03/motb.dat */
                { lbl_1_rodata_E64, 0x40087BCC, 0, 0x00051D60 }, /* char/nin03/motr.dat */
                { lbl_1_rodata_E78, 0x40131100, 0, 0x000B959C }, /* char/nin03/motf.dat */
                { lbl_1_rodata_E8C, 0x400A6764, 0, 0x00068C0C }, /* char/nin03/motp.dat */
                { lbl_1_rodata_EA0, 0x40012FBC, 0, 0x0000B8B4 }, /* char/nin03/motc.dat */
                { lbl_1_rodata_EB4, 0x400D8264, 0, 0x0007FB2C }, /* char/nin03/mote.dat */
                { lbl_1_rodata_EC8, 0x400336E0, 0, 0x0001FB54 }, /* char/nin03/moto.dat */
                { lbl_1_rodata_EDC, 0x40097B24, 0, 0x0005BFD4 }, /* char/nin03/motbs.dat */
                { lbl_1_rodata_EF4, 0x400DB6D8, 0, 0x0008A5A8 }, /* char/nin03/motbt.dat */
                { lbl_1_rodata_F0C, 0x4005C2A8, 0, 0x00037D20 }, /* char/nin03/motrt.dat */
                { lbl_1_rodata_F24, 0x40028810, 0, 0x000166D8 }, /* char/nin03/motrm.dat */
                { lbl_1_rodata_F3C, 0x400B49C8, 0, 0x0006945C }, /* char/nin03/motfm.dat */
                { lbl_1_rodata_F54, 0x40008818, 0, 0x000020E4 }, /* char/nin03/motrtoy.dat */
                { lbl_1_rodata_F6C, 0x40033FDC, 0, 0x0001CBB8 }, /* char/nin03/motes.dat */
                { lbl_1_rodata_F84, 0x400B0014, 0, 0x0006799C }, /* char/nin03/motem.dat */
                { lbl_1_rodata_F9C, 0x4001FD7C, 0, 0x00010980 }, /* char/nin03/motec.dat */
                { lbl_1_rodata_FB4, 0x4007D1FC, 0, 0x0004E52C }, /* char/nin03/motpm.dat */
            },
            { /* Character 4 */
                { lbl_1_rodata_FCC, 0x4001DA50, 0, 0x00014788 }, /* char/nin04/model0.dat */
                { lbl_1_rodata_FE4, 0x40012940, 0, 0x0000C298 }, /* char/nin04/model1.dat */
                { lbl_1_rodata_FFC, 0x4013237C, 0, 0x000B23F4 }, /* char/nin04/motb.dat */
                { lbl_1_rodata_1010, 0x40081A98, 0, 0x0004CB58 }, /* char/nin04/motr.dat */
                { lbl_1_rodata_1024, 0x40111B24, 0, 0x000960A8 }, /* char/nin04/motf.dat */
                { lbl_1_rodata_1038, 0x400A2B98, 0, 0x0005F0C8 }, /* char/nin04/motp.dat */
                { lbl_1_rodata_104C, 0x40012EA4, 0, 0x00009728 }, /* char/nin04/motc.dat */
                { lbl_1_rodata_1060, 0x400E90EC, 0, 0x0007A0E0 }, /* char/nin04/mote.dat */
                { lbl_1_rodata_1074, 0x40041E74, 0, 0x00028DE4 }, /* char/nin04/moto.dat */
                { lbl_1_rodata_1088, 0x400C3950, 0, 0x0006D9C4 }, /* char/nin04/motbs.dat */
                { lbl_1_rodata_10A0, 0x400E86C4, 0, 0x00085C5C }, /* char/nin04/motbt.dat */
                { lbl_1_rodata_10B8, 0x400533EC, 0, 0x00031060 }, /* char/nin04/motrt.dat */
                { lbl_1_rodata_10D0, 0x40025F4C, 0, 0x00013D14 }, /* char/nin04/motrm.dat */
                { lbl_1_rodata_10E8, 0x400B0F20, 0, 0x0005D338 }, /* char/nin04/motfm.dat */
                { lbl_1_rodata_1100, 0x40008818, 0, 0x000020E4 }, /* char/nin04/motrtoy.dat */
                { lbl_1_rodata_1118, 0x40031884, 0, 0x00016B50 }, /* char/nin04/motes.dat */
                { lbl_1_rodata_1130, 0x4008C71C, 0, 0x00043DC0 }, /* char/nin04/motem.dat */
                { lbl_1_rodata_1148, 0x400549C4, 0, 0x0002FF4C }, /* char/nin04/motec.dat */
                { lbl_1_rodata_1160, 0x400809E8, 0, 0x0004A090 }, /* char/nin04/motpm.dat */
            },
            { /* Character 5 */
                { lbl_1_rodata_1178, 0x40022118, 0, 0x000187C0 }, /* char/nin05/model0.dat */
                { lbl_1_rodata_1190, 0x400123C0, 0, 0x0000BFF0 }, /* char/nin05/model1.dat */
                { lbl_1_rodata_11A8, 0x401105D8, 0, 0x0009DEE4 }, /* char/nin05/motb.dat */
                { lbl_1_rodata_11BC, 0x4007C9BC, 0, 0x0004BF30 }, /* char/nin05/motr.dat */
                { lbl_1_rodata_11D0, 0x400E14AC, 0, 0x00080610 }, /* char/nin05/motf.dat */
                { lbl_1_rodata_11E4, 0x400998D8, 0, 0x0005BACC }, /* char/nin05/motp.dat */
                { lbl_1_rodata_11F8, 0x400106DC, 0, 0x00008198 }, /* char/nin05/motc.dat */
                { lbl_1_rodata_120C, 0x4009FA28, 0, 0x000539A0 }, /* char/nin05/mote.dat */
                { lbl_1_rodata_1220, 0x400336E0, 0, 0x0001FB54 }, /* char/nin05/moto.dat */
                { lbl_1_rodata_1234, 0x400A8E34, 0, 0x0006014C }, /* char/nin05/motbs.dat */
                { lbl_1_rodata_124C, 0x400D54C0, 0, 0x0007955C }, /* char/nin05/motbt.dat */
                { lbl_1_rodata_1264, 0x400515E0, 0, 0x000313A8 }, /* char/nin05/motrt.dat */
                { lbl_1_rodata_127C, 0x400222F4, 0, 0x00011BC4 }, /* char/nin05/motrm.dat */
                { lbl_1_rodata_1294, 0x4008C8EC, 0, 0x0004B990 }, /* char/nin05/motfm.dat */
                { lbl_1_rodata_12AC, 0x40008818, 0, 0x000020E4 }, /* char/nin05/motrtoy.dat */
                { lbl_1_rodata_12C4, 0x40027FD0, 0, 0x00016A28 }, /* char/nin05/motes.dat */
                { lbl_1_rodata_12DC, 0x4007C894, 0, 0x00041110 }, /* char/nin05/motem.dat */
                { lbl_1_rodata_12F4, 0x400215A8, 0, 0x0000F608 }, /* char/nin05/motec.dat */
                { lbl_1_rodata_130C, 0x40078314, 0, 0x00047044 }, /* char/nin05/motpm.dat */
            },
            { /* Character 6 */
                { lbl_1_rodata_1324, 0x40018A20, 0, 0x00012304 }, /* char/nin06/model0.dat */
                { lbl_1_rodata_133C, 0x4000F780, 0, 0x0000AB70 }, /* char/nin06/model1.dat */
                { lbl_1_rodata_1354, 0x4013CF18, 0, 0x000B1C0C }, /* char/nin06/motb.dat */
                { lbl_1_rodata_1368, 0x4007C0F4, 0, 0x00043FEC }, /* char/nin06/motr.dat */
                { lbl_1_rodata_137C, 0x40168A8E, 0, 0x000C7B48 }, /* char/nin06/motf.dat */
                { lbl_1_rodata_1390, 0x400CB844, 0, 0x00070960 }, /* char/nin06/motp.dat */
                { lbl_1_rodata_13A4, 0x400148AC, 0, 0x0000A648 }, /* char/nin06/motc.dat */
                { lbl_1_rodata_13B8, 0x400EE648, 0, 0x0007AE00 }, /* char/nin06/mote.dat */
                { lbl_1_rodata_13CC, 0x40047D12, 0, 0x0002EC54 }, /* char/nin06/moto.dat */
                { lbl_1_rodata_13E0, 0x400C2BF0, 0, 0x0006A444 }, /* char/nin06/motbs.dat */
                { lbl_1_rodata_13F8, 0x40101FDC, 0, 0x00091AE8 }, /* char/nin06/motbt.dat */
                { lbl_1_rodata_1410, 0x400539F4, 0, 0x0002D7C0 }, /* char/nin06/motrt.dat */
                { lbl_1_rodata_1428, 0x40020FAC, 0, 0x0000FF98 }, /* char/nin06/motrm.dat */
                { lbl_1_rodata_1440, 0x400C0E98, 0, 0x00069510 }, /* char/nin06/motfm.dat */
                { lbl_1_rodata_1458, 0x40008818, 0, 0x000020E4 }, /* char/nin06/motrtoy.dat */
                { lbl_1_rodata_1470, 0x4002E910, 0, 0x00016C4C }, /* char/nin06/motes.dat */
                { lbl_1_rodata_1488, 0x4008244C, 0, 0x00042898 }, /* char/nin06/motem.dat */
                { lbl_1_rodata_14A0, 0x40068A10, 0, 0x000349DC }, /* char/nin06/motec.dat */
                { lbl_1_rodata_14B8, 0x400A0264, 0, 0x00059150 }, /* char/nin06/motpm.dat */
            },
            { /* Character 7 */
                { lbl_1_rodata_14D0, 0x4001C328, 0, 0x0001365C }, /* char/nin07/model0.dat */
                { lbl_1_rodata_14E8, 0x4000EAE0, 0, 0x00008F28 }, /* char/nin07/model1.dat */
                { lbl_1_rodata_1500, 0x4010FA88, 0, 0x000A27D4 }, /* char/nin07/motb.dat */
                { lbl_1_rodata_1514, 0x40066668, 0, 0x0003D364 }, /* char/nin07/motr.dat */
                { lbl_1_rodata_1528, 0x400E652C, 0, 0x00086F50 }, /* char/nin07/motf.dat */
                { lbl_1_rodata_153C, 0x4009AC90, 0, 0x00059FFC }, /* char/nin07/motp.dat */
                { lbl_1_rodata_1550, 0x4000E7B8, 0, 0x00006DB8 }, /* char/nin07/motc.dat */
                { lbl_1_rodata_1564, 0x4008726C, 0, 0x00046644 }, /* char/nin07/mote.dat */
                { lbl_1_rodata_1578, 0x400336E0, 0, 0x0001FB54 }, /* char/nin07/moto.dat */
                { lbl_1_rodata_158C, 0x400A53A0, 0, 0x000630CC }, /* char/nin07/motbs.dat */
                { lbl_1_rodata_15A4, 0x400D6FAC, 0, 0x0007DF0C }, /* char/nin07/motbt.dat */
                { lbl_1_rodata_15BC, 0x40044700, 0, 0x00029814 }, /* char/nin07/motrt.dat */
                { lbl_1_rodata_15D4, 0x4001C324, 0, 0x0000F15C }, /* char/nin07/motrm.dat */
                { lbl_1_rodata_15EC, 0x400886A4, 0, 0x0004B898 }, /* char/nin07/motfm.dat */
                { lbl_1_rodata_1604, 0x40008818, 0, 0x000020E4 }, /* char/nin07/motrtoy.dat */
                { lbl_1_rodata_161C, 0x40022B8C, 0, 0x00012974 }, /* char/nin07/motes.dat */
                { lbl_1_rodata_1634, 0x40063D64, 0, 0x00034018 }, /* char/nin07/motem.dat */
                { lbl_1_rodata_164C, 0x4001C110, 0, 0x0000C51C }, /* char/nin07/motec.dat */
                { lbl_1_rodata_1664, 0x40076714, 0, 0x0004493C }, /* char/nin07/motpm.dat */
            },
            { /* Character 8 */
                { lbl_1_rodata_167C, 0x4001D77C, 0, 0x00014104 }, /* char/nin08/model0.dat */
                { lbl_1_rodata_1694, 0x400103C0, 0, 0x00009A1C }, /* char/nin08/model1.dat */
                { lbl_1_rodata_16AC, 0x40117B00, 0, 0x000A6F84 }, /* char/nin08/motb.dat */
                { lbl_1_rodata_16C0, 0x4006BCEC, 0, 0x00040324 }, /* char/nin08/motr.dat */
                { lbl_1_rodata_16D4, 0x400D98F8, 0, 0x0007FB74 }, /* char/nin08/motf.dat */
                { lbl_1_rodata_16E8, 0x40093A58, 0, 0x00058A8C }, /* char/nin08/motp.dat */
                { lbl_1_rodata_16FC, 0x4000E7B8, 0, 0x00006DB8 }, /* char/nin08/motc.dat */
                { lbl_1_rodata_1710, 0x4007CFC8, 0, 0x00040EC8 }, /* char/nin08/mote.dat */
                { lbl_1_rodata_1724, 0x400336E0, 0, 0x0001FB54 }, /* char/nin08/moto.dat */
                { lbl_1_rodata_1738, 0x400AB488, 0, 0x000661EC }, /* char/nin08/motbs.dat */
                { lbl_1_rodata_1750, 0x400E19AC, 0, 0x000845D0 }, /* char/nin08/motbt.dat */
                { lbl_1_rodata_1768, 0x4003FADC, 0, 0x00026A5C }, /* char/nin08/motrt.dat */
                { lbl_1_rodata_1780, 0x4001999C, 0, 0x0000DA24 }, /* char/nin08/motrm.dat */
                { lbl_1_rodata_1798, 0x4007BA70, 0, 0x00044304 }, /* char/nin08/motfm.dat */
                { lbl_1_rodata_17B0, 0x40008818, 0, 0x000020E4 }, /* char/nin08/motrtoy.dat */
                { lbl_1_rodata_17C8, 0x40016644, 0, 0x0000A0DC }, /* char/nin08/motes.dat */
                { lbl_1_rodata_17E0, 0x4005C0D0, 0, 0x0002FB84 }, /* char/nin08/motem.dat */
                { lbl_1_rodata_17F8, 0x4001F4FC, 0, 0x0000E1F0 }, /* char/nin08/motec.dat */
                { lbl_1_rodata_1810, 0x400709A4, 0, 0x00044690 }, /* char/nin08/motpm.dat */
            },
            { /* Character 9 */
                { lbl_1_rodata_1828, 0x40018B54, 0, 0x00012A70 }, /* char/nin09/model0.dat */
                { lbl_1_rodata_1840, 0x4000D540, 0, 0x00009CC0 }, /* char/nin09/model1.dat */
                { lbl_1_rodata_1858, 0x40107C04, 0, 0x0009D8F4 }, /* char/nin09/motb.dat */
                { lbl_1_rodata_186C, 0x400B8928, 0, 0x00074F60 }, /* char/nin09/motr.dat */
                { lbl_1_rodata_1880, 0x40151EC8, 0, 0x000C9210 }, /* char/nin09/motf.dat */
                { lbl_1_rodata_1894, 0x400A1FFC, 0, 0x00062E00 }, /* char/nin09/motp.dat */
                { lbl_1_rodata_18A8, 0x400168E4, 0, 0x0000AF00 }, /* char/nin09/motc.dat */
                { lbl_1_rodata_18BC, 0x400DD0B8, 0, 0x00078630 }, /* char/nin09/mote.dat */
                { lbl_1_rodata_18D0, 0x400336E0, 0, 0x0001FB54 }, /* char/nin09/moto.dat */
                { lbl_1_rodata_18E4, 0x400A4474, 0, 0x0005F184 }, /* char/nin09/motbs.dat */
                { lbl_1_rodata_18FC, 0x400D4484, 0, 0x0007D28C }, /* char/nin09/motbt.dat */
                { lbl_1_rodata_1914, 0x4008874C, 0, 0x00057EDC }, /* char/nin09/motrt.dat */
                { lbl_1_rodata_192C, 0x4002F2D8, 0, 0x0001BCEC }, /* char/nin09/motrm.dat */
                { lbl_1_rodata_1944, 0x400CCDA4, 0, 0x00071998 }, /* char/nin09/motfm.dat */
                { lbl_1_rodata_195C, 0x40008818, 0, 0x000020E4 }, /* char/nin09/motrtoy.dat */
                { lbl_1_rodata_1974, 0x4003275C, 0, 0x0001A2A0 }, /* char/nin09/motes.dat */
                { lbl_1_rodata_198C, 0x40089B0C, 0, 0x000497A4 }, /* char/nin09/motem.dat */
                { lbl_1_rodata_19A4, 0x4004B5A0, 0, 0x000285D0 }, /* char/nin09/motec.dat */
                { lbl_1_rodata_19BC, 0x400853B4, 0, 0x0005016C }, /* char/nin09/motpm.dat */
            },
            { /* Character 10 */
                { lbl_1_rodata_19D4, 0x40020F10, 0, 0x000147E0 }, /* char/nin10/model0.dat */
                { lbl_1_rodata_19EC, 0x400124A0, 0, 0x0000C3F4 }, /* char/nin10/model1.dat */
                { lbl_1_rodata_1A04, 0x400F9290, 0, 0x00096FD0 }, /* char/nin10/motb.dat */
                { lbl_1_rodata_1A18, 0x4006B574, 0, 0x0003CF38 }, /* char/nin10/motr.dat */
                { lbl_1_rodata_1A2C, 0x400EE1BC, 0, 0x00087D8C }, /* char/nin10/motf.dat */
                { lbl_1_rodata_1A40, 0x400AB2C4, 0, 0x00068094 }, /* char/nin10/motp.dat */
                { lbl_1_rodata_1A54, 0x40010A54, 0, 0x00007F68 }, /* char/nin10/motc.dat */
                { lbl_1_rodata_1A68, 0x400E1784, 0, 0x0007F724 }, /* char/nin10/mote.dat */
                { lbl_1_rodata_1A7C, 0x400336E0, 0, 0x0001FB54 }, /* char/nin10/moto.dat */
                { lbl_1_rodata_1A90, 0x40091F94, 0, 0x00056A60 }, /* char/nin10/motbs.dat */
                { lbl_1_rodata_1AA8, 0x400BE518, 0, 0x00073388 }, /* char/nin10/motbt.dat */
                { lbl_1_rodata_1AC0, 0x40047DD8, 0, 0x00029650 }, /* char/nin10/motrt.dat */
                { lbl_1_rodata_1AD8, 0x4001C698, 0, 0x0000E3C8 }, /* char/nin10/motrm.dat */
                { lbl_1_rodata_1AF0, 0x40086AF0, 0, 0x00047900 }, /* char/nin10/motfm.dat */
                { lbl_1_rodata_1B08, 0x40008818, 0, 0x000020E4 }, /* char/nin10/motrtoy.dat */
                { lbl_1_rodata_1B20, 0x400308B8, 0, 0x0001A5FC }, /* char/nin10/motes.dat */
                { lbl_1_rodata_1B38, 0x40076A98, 0, 0x0003FAD4 }, /* char/nin10/motem.dat */
                { lbl_1_rodata_1B50, 0x40056B08, 0, 0x000305E4 }, /* char/nin10/motec.dat */
                { lbl_1_rodata_1B68, 0x4007A8D4, 0, 0x000499BC }, /* char/nin10/motpm.dat */
            },
            { /* Character 11 */
                { lbl_1_rodata_1B80, 0x4001F64C, 0, 0x00017088 }, /* char/nin11/model0.dat */
                { lbl_1_rodata_1B98, 0x40012BE0, 0, 0x0000CC14 }, /* char/nin11/model1.dat */
                { lbl_1_rodata_1BB0, 0x400E6588, 0, 0x0008F334 }, /* char/nin11/motb.dat */
                { lbl_1_rodata_1BC4, 0x40067440, 0, 0x0003F104 }, /* char/nin11/motr.dat */
                { lbl_1_rodata_1BD8, 0x400DE890, 0, 0x00084AB0 }, /* char/nin11/motf.dat */
                { lbl_1_rodata_1BEC, 0x40092E84, 0, 0x0005A534 }, /* char/nin11/motp.dat */
                { lbl_1_rodata_1C00, 0x4000FC7C, 0, 0x00008638 }, /* char/nin11/motc.dat */
                { lbl_1_rodata_1C14, 0x400BE42C, 0, 0x0006D45C }, /* char/nin11/mote.dat */
                { lbl_1_rodata_1C28, 0x400336E0, 0, 0x0001FB54 }, /* char/nin11/moto.dat */
                { lbl_1_rodata_1C3C, 0x4008E150, 0, 0x000578B0 }, /* char/nin11/motbs.dat */
                { lbl_1_rodata_1C54, 0x400BA6DC, 0, 0x0007140C }, /* char/nin11/motbt.dat */
                { lbl_1_rodata_1C6C, 0x400454DC, 0, 0x00029F28 }, /* char/nin11/motrt.dat */
                { lbl_1_rodata_1C84, 0x40020BD4, 0, 0x00012240 }, /* char/nin11/motrm.dat */
                { lbl_1_rodata_1C9C, 0x40088D90, 0, 0x0004D564 }, /* char/nin11/motfm.dat */
                { lbl_1_rodata_1CB4, 0x40008818, 0, 0x000020E4 }, /* char/nin11/motrtoy.dat */
                { lbl_1_rodata_1CCC, 0x40035530, 0, 0x0001D674 }, /* char/nin11/motes.dat */
                { lbl_1_rodata_1CE4, 0x40093360, 0, 0x000538BC }, /* char/nin11/motem.dat */
                { lbl_1_rodata_1CFC, 0x40024AAC, 0, 0x00013A1C }, /* char/nin11/motec.dat */
                { lbl_1_rodata_1D14, 0x40073F90, 0, 0x00045BD0 }, /* char/nin11/motpm.dat */
            },
            { /* Character 12 */
                { lbl_1_rodata_1D2C, 0x40020FDC, 0, 0x00017938 }, /* char/nin12/model0.dat */
                { lbl_1_rodata_1D44, 0x4000DFC0, 0, 0x0000A1FC }, /* char/nin12/model1.dat */
                { lbl_1_rodata_1D5C, 0x40104EE0, 0, 0x0009854C }, /* char/nin12/motb.dat */
                { lbl_1_rodata_1D70, 0x4009AEF8, 0, 0x0005A6AC }, /* char/nin12/motr.dat */
                { lbl_1_rodata_1D84, 0x40119934, 0, 0x0009E218 }, /* char/nin12/motf.dat */
                { lbl_1_rodata_1D98, 0x400A1054, 0, 0x0005F8A4 }, /* char/nin12/motp.dat */
                { lbl_1_rodata_1DAC, 0x400134A4, 0, 0x00009148 }, /* char/nin12/motc.dat */
                { lbl_1_rodata_1DC0, 0x40093E94, 0, 0x00048400 }, /* char/nin12/mote.dat */
                { lbl_1_rodata_1DD4, 0x400336E0, 0, 0x0001FB54 }, /* char/nin12/moto.dat */
                { lbl_1_rodata_1DE8, 0x400A18B4, 0, 0x0005CD34 }, /* char/nin12/motbs.dat */
                { lbl_1_rodata_1E00, 0x400C7D2C, 0, 0x00070F4C }, /* char/nin12/motbt.dat */
                { lbl_1_rodata_1E18, 0x4007BD40, 0, 0x000495C0 }, /* char/nin12/motrt.dat */
                { lbl_1_rodata_1E30, 0x400454C4, 0, 0x00023B4C }, /* char/nin12/motrm.dat */
                { lbl_1_rodata_1E48, 0x400B3964, 0, 0x0006004C }, /* char/nin12/motfm.dat */
                { lbl_1_rodata_1E60, 0x40008818, 0, 0x000020E4 }, /* char/nin12/motrtoy.dat */
                { lbl_1_rodata_1E78, 0x40024D38, 0, 0x0001112C }, /* char/nin12/motes.dat */
                { lbl_1_rodata_1E90, 0x40067F14, 0, 0x00032FC0 }, /* char/nin12/motem.dat */
                { lbl_1_rodata_1EA8, 0x40026204, 0, 0x000113EC }, /* char/nin12/motec.dat */
                { lbl_1_rodata_1EC0, 0x4008892C, 0, 0x000514F0 }, /* char/nin12/motpm.dat */
            },
            { /* Character 13 */
                { lbl_1_rodata_1ED8, 0x400195B0, 0, 0x0000F888 }, /* char/nin13/model0.dat */
                { lbl_1_rodata_1EF0, 0x4000E380, 0, 0x00009378 }, /* char/nin13/model1.dat */
                { lbl_1_rodata_1F08, 0x400EF6F4, 0, 0x00087E20 }, /* char/nin13/motb.dat */
                { lbl_1_rodata_1F1C, 0x40072704, 0, 0x000451F4 }, /* char/nin13/motr.dat */
                { lbl_1_rodata_1F30, 0x400EBFF4, 0, 0x00087764 }, /* char/nin13/motf.dat */
                { lbl_1_rodata_1F44, 0x40089EA0, 0, 0x00052F04 }, /* char/nin13/motp.dat */
                { lbl_1_rodata_1F58, 0x400141B4, 0, 0x0000A2C8 }, /* char/nin13/motc.dat */
                { lbl_1_rodata_1F6C, 0x40094FF8, 0, 0x0004F18C }, /* char/nin13/mote.dat */
                { lbl_1_rodata_1F80, 0x400336E0, 0, 0x0001FB54 }, /* char/nin13/moto.dat */
                { lbl_1_rodata_1F94, 0x4009616C, 0, 0x00052220 }, /* char/nin13/motbs.dat */
                { lbl_1_rodata_1FAC, 0x400C5080, 0, 0x0006ED60 }, /* char/nin13/motbt.dat */
                { lbl_1_rodata_1FC4, 0x4005176C, 0, 0x00030F20 }, /* char/nin13/motrt.dat */
                { lbl_1_rodata_1FDC, 0x4001DED8, 0, 0x0000F9A0 }, /* char/nin13/motrm.dat */
                { lbl_1_rodata_1FF4, 0x40098430, 0, 0x00052CC8 }, /* char/nin13/motfm.dat */
                { lbl_1_rodata_200C, 0x40008818, 0, 0x000020E4 }, /* char/nin13/motrtoy.dat */
                { lbl_1_rodata_2024, 0x40024050, 0, 0x00012908 }, /* char/nin13/motes.dat */
                { lbl_1_rodata_203C, 0x4006A1CC, 0, 0x00038C18 }, /* char/nin13/motem.dat */
                { lbl_1_rodata_2054, 0x40026AA8, 0, 0x00011794 }, /* char/nin13/motec.dat */
                { lbl_1_rodata_206C, 0x40070630, 0, 0x000434F4 }, /* char/nin13/motpm.dat */
            },
            { /* Character 14 */
                { lbl_1_rodata_2084, 0x40015CE0, 0, 0x0000E0D0 }, /* char/nin14/model0.dat */
                { lbl_1_rodata_209C, 0x40010700, 0, 0x00009E1C }, /* char/nin14/model1.dat */
                { lbl_1_rodata_20B4, 0x40154778, 0, 0x0008BE88 }, /* char/nin14/motb.dat */
                { lbl_1_rodata_20C8, 0x4007F278, 0, 0x00035D84 }, /* char/nin14/motr.dat */
                { lbl_1_rodata_20DC, 0x4012CA1C, 0, 0x000861DC }, /* char/nin14/motf.dat */
                { lbl_1_rodata_20F0, 0x400A8F9C, 0, 0x0004CE10 }, /* char/nin14/motp.dat */
                { lbl_1_rodata_2104, 0x40019014, 0, 0x0000AF08 }, /* char/nin14/motc.dat */
                { lbl_1_rodata_2118, 0x400BBE68, 0, 0x0004AB50 }, /* char/nin14/mote.dat */
                { lbl_1_rodata_212C, 0x400338F0, 0, 0x0001FCB0 }, /* char/nin14/moto.dat */
                { lbl_1_rodata_2140, 0x400C4404, 0, 0x0004C890 }, /* char/nin14/motbs.dat */
                { lbl_1_rodata_2158, 0x401286C4, 0, 0x00078574 }, /* char/nin14/motbt.dat */
                { lbl_1_rodata_2170, 0x4007973C, 0, 0x0003346C }, /* char/nin14/motrt.dat */
                { lbl_1_rodata_2188, 0x40031838, 0, 0x000141E8 }, /* char/nin14/motrm.dat */
                { lbl_1_rodata_21A0, 0x400C2CC0, 0, 0x000536A8 }, /* char/nin14/motfm.dat */
                { lbl_1_rodata_21B8, 0x40008818, 0, 0x000020E4 }, /* char/nin14/motrtoy.dat */
                { lbl_1_rodata_21D0, 0x40034FAC, 0, 0x00014150 }, /* char/nin14/motes.dat */
                { lbl_1_rodata_21E8, 0x400943AC, 0, 0x0003BBA8 }, /* char/nin14/motem.dat */
                { lbl_1_rodata_2200, 0x400224C0, 0, 0x0000CC9C }, /* char/nin14/motec.dat */
                { lbl_1_rodata_2218, 0x400A5C48, 0, 0x0004B294 }, /* char/nin14/motpm.dat */
            },
            { /* Character 15 */
                { lbl_1_rodata_2230, 0x40019EF0, 0, 0x00010BDC }, /* char/nin15/model0.dat */
                { lbl_1_rodata_2248, 0x400118C0, 0, 0x0000A8D8 }, /* char/nin15/model1.dat */
                { lbl_1_rodata_2260, 0x40126028, 0, 0x000AD834 }, /* char/nin15/motb.dat */
                { lbl_1_rodata_2274, 0x4008C048, 0, 0x00052820 }, /* char/nin15/motr.dat */
                { lbl_1_rodata_2288, 0x4013496C, 0, 0x000B4438 }, /* char/nin15/motf.dat */
                { lbl_1_rodata_229C, 0x400AB858, 0, 0x000691C4 }, /* char/nin15/motp.dat */
                { lbl_1_rodata_22B0, 0x400190E8, 0, 0x0000E258 }, /* char/nin15/motc.dat */
                { lbl_1_rodata_22C4, 0x400A9A90, 0, 0x0005FFE0 }, /* char/nin15/mote.dat */
                { lbl_1_rodata_22D8, 0x400336E0, 0, 0x0001FB54 }, /* char/nin15/moto.dat */
                { lbl_1_rodata_22EC, 0x400B5FB8, 0, 0x0006A600 }, /* char/nin15/motbs.dat */
                { lbl_1_rodata_2304, 0x400F0C14, 0, 0x0008C2A0 }, /* char/nin15/motbt.dat */
                { lbl_1_rodata_231C, 0x400622F8, 0, 0x0003919C }, /* char/nin15/motrt.dat */
                { lbl_1_rodata_2334, 0x400267BC, 0, 0x00014688 }, /* char/nin15/motrm.dat */
                { lbl_1_rodata_234C, 0x400B9E90, 0, 0x00067DE4 }, /* char/nin15/motfm.dat */
                { lbl_1_rodata_2364, 0x40008818, 0, 0x000020E4 }, /* char/nin15/motrtoy.dat */
                { lbl_1_rodata_237C, 0x40028F0C, 0, 0x00017220 }, /* char/nin15/motes.dat */
                { lbl_1_rodata_2394, 0x40078D24, 0, 0x00044850 }, /* char/nin15/motem.dat */
                { lbl_1_rodata_23AC, 0x40027374, 0, 0x00012BB8 }, /* char/nin15/motec.dat */
                { lbl_1_rodata_23C4, 0x4008B838, 0, 0x000552E4 }, /* char/nin15/motpm.dat */
            },
            { /* Character 16 */
                { lbl_1_rodata_23DC, 0x40016320, 0, 0x0000E1B8 }, /* char/nin16/model0.dat */
                { lbl_1_rodata_23F4, 0x40012C40, 0, 0x0000B6EC }, /* char/nin16/model1.dat */
                { lbl_1_rodata_240C, 0x400FF80C, 0, 0x0008E938 }, /* char/nin16/motb.dat */
                { lbl_1_rodata_2420, 0x40070840, 0, 0x0003FCE8 }, /* char/nin16/motr.dat */
                { lbl_1_rodata_2434, 0x4010B5D0, 0, 0x00090E6C }, /* char/nin16/motf.dat */
                { lbl_1_rodata_2448, 0x400997A4, 0, 0x00053410 }, /* char/nin16/motp.dat */
                { lbl_1_rodata_245C, 0x400166A4, 0, 0x0000A878 }, /* char/nin16/motc.dat */
                { lbl_1_rodata_2470, 0x4008C894, 0, 0x00044A10 }, /* char/nin16/mote.dat */
                { lbl_1_rodata_2484, 0x400336E0, 0, 0x0001FB54 }, /* char/nin16/moto.dat */
                { lbl_1_rodata_2498, 0x400A2460, 0, 0x00056EEC }, /* char/nin16/motbs.dat */
                { lbl_1_rodata_24B0, 0x400CCDD4, 0, 0x00071018 }, /* char/nin16/motbt.dat */
                { lbl_1_rodata_24C8, 0x4004E51C, 0, 0x0002BC28 }, /* char/nin16/motrt.dat */
                { lbl_1_rodata_24E0, 0x40023648, 0, 0x00012090 }, /* char/nin16/motrm.dat */
                { lbl_1_rodata_24F8, 0x400A5574, 0, 0x000547BC }, /* char/nin16/motfm.dat */
                { lbl_1_rodata_2510, 0x40008818, 0, 0x000020E4 }, /* char/nin16/motrtoy.dat */
                { lbl_1_rodata_2528, 0x40025C04, 0, 0x00011890 }, /* char/nin16/motes.dat */
                { lbl_1_rodata_2540, 0x40060CEC, 0, 0x0002FA5C }, /* char/nin16/motem.dat */
                { lbl_1_rodata_2558, 0x40023608, 0, 0x0000EFA0 }, /* char/nin16/motec.dat */
                { lbl_1_rodata_2570, 0x4007F2C4, 0, 0x00044BE0 }, /* char/nin16/motpm.dat */
            },
            { /* Character 17 */
                { lbl_1_rodata_2588, 0x4001D724, 0, 0x00012518 }, /* char/nin17/model0.dat */
                { lbl_1_rodata_25A0, 0x40012F00, 0, 0x0000AB08 }, /* char/nin17/model1.dat */
                { lbl_1_rodata_25B8, 0x40116F08, 0, 0x000AD338 }, /* char/nin17/motb.dat */
                { lbl_1_rodata_25CC, 0x40084C24, 0, 0x00053D9C }, /* char/nin17/motr.dat */
                { lbl_1_rodata_25E0, 0x40135798, 0, 0x000B8394 }, /* char/nin17/motf.dat */
                { lbl_1_rodata_25F4, 0x400AADDC, 0, 0x0006CCDC }, /* char/nin17/motp.dat */
                { lbl_1_rodata_2608, 0x4001C178, 0, 0x0000F070 }, /* char/nin17/motc.dat */
                { lbl_1_rodata_261C, 0x4009FD44, 0, 0x00059D14 }, /* char/nin17/mote.dat */
                { lbl_1_rodata_2630, 0x400336E0, 0, 0x0001FB54 }, /* char/nin17/moto.dat */
                { lbl_1_rodata_2644, 0x400A7920, 0, 0x00065C10 }, /* char/nin17/motbs.dat */
                { lbl_1_rodata_265C, 0x400E9BD8, 0, 0x0008FE10 }, /* char/nin17/motbt.dat */
                { lbl_1_rodata_2674, 0x40060FF0, 0, 0x0003D40C }, /* char/nin17/motrt.dat */
                { lbl_1_rodata_268C, 0x40021838, 0, 0x000124B0 }, /* char/nin17/motrm.dat */
                { lbl_1_rodata_26A4, 0x400AB3E4, 0, 0x00061F70 }, /* char/nin17/motfm.dat */
                { lbl_1_rodata_26BC, 0x40008818, 0, 0x000020E4 }, /* char/nin17/motrtoy.dat */
                { lbl_1_rodata_26D4, 0x4002D7C4, 0, 0x00018638 }, /* char/nin17/motes.dat */
                { lbl_1_rodata_26EC, 0x40074AAC, 0, 0x00041518 }, /* char/nin17/motem.dat */
                { lbl_1_rodata_2704, 0x40024294, 0, 0x00011B30 }, /* char/nin17/motec.dat */
                { lbl_1_rodata_271C, 0x4008A608, 0, 0x000585B8 }, /* char/nin17/motpm.dat */
            },
            { /* Character 18 */
                { lbl_1_rodata_2734, 0x40017DE0, 0, 0x00010298 }, /* char/nin18/model0.dat */
                { lbl_1_rodata_274C, 0x4000F020, 0, 0x00008B10 }, /* char/nin18/model1.dat */
                { lbl_1_rodata_2764, 0x400DAAA8, 0, 0x0007AA20 }, /* char/nin18/motb.dat */
                { lbl_1_rodata_2778, 0x40061E2C, 0, 0x0003B288 }, /* char/nin18/motr.dat */
                { lbl_1_rodata_278C, 0x400F2DE8, 0, 0x0009193C }, /* char/nin18/motf.dat */
                { lbl_1_rodata_27A0, 0x4008BA4C, 0, 0x0004EDD0 }, /* char/nin18/motp.dat */
                { lbl_1_rodata_27B4, 0x4001759C, 0, 0x0000CE34 }, /* char/nin18/motc.dat */
                { lbl_1_rodata_27C8, 0x400902F4, 0, 0x00048998 }, /* char/nin18/mote.dat */
                { lbl_1_rodata_27DC, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin18/moto.dat */
                { lbl_1_rodata_27F0, 0x40083B34, 0, 0x0004AA34 }, /* char/nin18/motbs.dat */
                { lbl_1_rodata_2808, 0x400B496C, 0, 0x00065A40 }, /* char/nin18/motbt.dat */
                { lbl_1_rodata_2820, 0x40044404, 0, 0x00029CC4 }, /* char/nin18/motrt.dat */
                { lbl_1_rodata_2838, 0x4001BFB0, 0, 0x0000F618 }, /* char/nin18/motrm.dat */
                { lbl_1_rodata_2850, 0x40090A20, 0, 0x00051B98 }, /* char/nin18/motfm.dat */
                { lbl_1_rodata_2868, 0x40008818, 0, 0x000020E4 }, /* char/nin18/motrtoy.dat */
                { lbl_1_rodata_2880, 0x4002B970, 0, 0x00015D70 }, /* char/nin18/motes.dat */
                { lbl_1_rodata_2898, 0x4006C460, 0, 0x00036D80 }, /* char/nin18/motem.dat */
                { lbl_1_rodata_28B0, 0x4001D874, 0, 0x0000C284 }, /* char/nin18/motec.dat */
                { lbl_1_rodata_28C8, 0x40071AF0, 0, 0x00040218 }, /* char/nin18/motpm.dat */
            },
            { /* Character 19 */
                { lbl_1_rodata_28E0, 0x4001ABB8, 0, 0x0001390C }, /* char/nin19/model0.dat */
                { lbl_1_rodata_28F8, 0x4000D5C0, 0, 0x00008CF0 }, /* char/nin19/model1.dat */
                { lbl_1_rodata_2910, 0x40101EE8, 0, 0x000961F4 }, /* char/nin19/motb.dat */
                { lbl_1_rodata_2924, 0x40079200, 0, 0x00048440 }, /* char/nin19/motr.dat */
                { lbl_1_rodata_2938, 0x400E8CEC, 0, 0x0008A344 }, /* char/nin19/motf.dat */
                { lbl_1_rodata_294C, 0x4009BE4C, 0, 0x0005D480 }, /* char/nin19/motp.dat */
                { lbl_1_rodata_2960, 0x4000D450, 0, 0x000074AC }, /* char/nin19/motc.dat */
                { lbl_1_rodata_2974, 0x40076AB0, 0, 0x0003CB84 }, /* char/nin19/mote.dat */
                { lbl_1_rodata_2988, 0x400336E0, 0, 0x0001FB54 }, /* char/nin19/moto.dat */
                { lbl_1_rodata_299C, 0x400950D0, 0, 0x00055BA4 }, /* char/nin19/motbs.dat */
                { lbl_1_rodata_29B4, 0x400D9190, 0, 0x0007EA58 }, /* char/nin19/motbt.dat */
                { lbl_1_rodata_29CC, 0x4004C4EC, 0, 0x0002D318 }, /* char/nin19/motrt.dat */
                { lbl_1_rodata_29E4, 0x4001D8DC, 0, 0x0000FA14 }, /* char/nin19/motrm.dat */
                { lbl_1_rodata_29FC, 0x400865F0, 0, 0x0004B7A8 }, /* char/nin19/motfm.dat */
                { lbl_1_rodata_2A14, 0x40008818, 0, 0x000020E4 }, /* char/nin19/motrtoy.dat */
                { lbl_1_rodata_2A2C, 0x40024D68, 0, 0x00012400 }, /* char/nin19/motes.dat */
                { lbl_1_rodata_2A44, 0x4004F114, 0, 0x00027734 }, /* char/nin19/motem.dat */
                { lbl_1_rodata_2A5C, 0x4001E6D4, 0, 0x0000DF94 }, /* char/nin19/motec.dat */
                { lbl_1_rodata_2A74, 0x4007E95C, 0, 0x0004B314 }, /* char/nin19/motpm.dat */
            },
            { /* Character 20 */
                { lbl_1_rodata_2A8C, 0x40022D3C, 0, 0x00019184 }, /* char/nin20/model0.dat */
                { lbl_1_rodata_2AA4, 0x4000FD40, 0, 0x0000B93C }, /* char/nin20/model1.dat */
                { lbl_1_rodata_2ABC, 0x4010D3F0, 0, 0x00096260 }, /* char/nin20/motb.dat */
                { lbl_1_rodata_2AD0, 0x40070C74, 0, 0x00040B74 }, /* char/nin20/motr.dat */
                { lbl_1_rodata_2AE4, 0x4010A880, 0, 0x0008BDC4 }, /* char/nin20/motf.dat */
                { lbl_1_rodata_2AF8, 0x4008BAF0, 0, 0x0004FA1C }, /* char/nin20/motp.dat */
                { lbl_1_rodata_2B0C, 0x4001396C, 0, 0x00009320 }, /* char/nin20/motc.dat */
                { lbl_1_rodata_2B20, 0x4008AF98, 0, 0x000421C4 }, /* char/nin20/mote.dat */
                { lbl_1_rodata_2B34, 0x400336E0, 0, 0x0001FB54 }, /* char/nin20/moto.dat */
                { lbl_1_rodata_2B48, 0x4008CB38, 0, 0x0004AE80 }, /* char/nin20/motbs.dat */
                { lbl_1_rodata_2B60, 0x400E3B50, 0, 0x0007ECDC }, /* char/nin20/motbt.dat */
                { lbl_1_rodata_2B78, 0x4004EE38, 0, 0x0002CF3C }, /* char/nin20/motrt.dat */
                { lbl_1_rodata_2B90, 0x40021FD0, 0, 0x0001206C }, /* char/nin20/motrm.dat */
                { lbl_1_rodata_2BA8, 0x400A16DC, 0, 0x000501F8 }, /* char/nin20/motfm.dat */
                { lbl_1_rodata_2BC0, 0x40008818, 0, 0x000020E4 }, /* char/nin20/motrtoy.dat */
                { lbl_1_rodata_2BD8, 0x4002324C, 0, 0x0000FFB0 }, /* char/nin20/motes.dat */
                { lbl_1_rodata_2BF0, 0x400670B8, 0, 0x00030B0C }, /* char/nin20/motem.dat */
                { lbl_1_rodata_2C08, 0x40020080, 0, 0x0000DC28 }, /* char/nin20/motec.dat */
                { lbl_1_rodata_2C20, 0x40072C38, 0, 0x0004023C }, /* char/nin20/motpm.dat */
            },
            { /* Character 21 */
                { lbl_1_rodata_2C38, 0x4001881C, 0, 0x00010B50 }, /* char/nin21/model0.dat */
                { lbl_1_rodata_2C50, 0x4000F500, 0, 0x00009DA8 }, /* char/nin21/model1.dat */
                { lbl_1_rodata_2C68, 0x4012453C, 0, 0x000A4390 }, /* char/nin21/motb.dat */
                { lbl_1_rodata_2C7C, 0x40082A20, 0, 0x000450B4 }, /* char/nin21/motr.dat */
                { lbl_1_rodata_2C90, 0x40110178, 0, 0x000931C8 }, /* char/nin21/motf.dat */
                { lbl_1_rodata_2CA4, 0x400A61F8, 0, 0x0005ABAC }, /* char/nin21/motp.dat */
                { lbl_1_rodata_2CB8, 0x40014210, 0, 0x00009180 }, /* char/nin21/motc.dat */
                { lbl_1_rodata_2CCC, 0x400BE25C, 0, 0x000631D8 }, /* char/nin21/mote.dat */
                { lbl_1_rodata_2CE0, 0x4004F674, 0, 0x0002E878 }, /* char/nin21/moto.dat */
                { lbl_1_rodata_2CF4, 0x400B3CE8, 0, 0x00061BE4 }, /* char/nin21/motbs.dat */
                { lbl_1_rodata_2D0C, 0x400DFDF0, 0, 0x0007AF30 }, /* char/nin21/motbt.dat */
                { lbl_1_rodata_2D24, 0x40058578, 0, 0x0002E368 }, /* char/nin21/motrt.dat */
                { lbl_1_rodata_2D3C, 0x40023878, 0, 0x00011438 }, /* char/nin21/motrm.dat */
                { lbl_1_rodata_2D54, 0x4009152C, 0, 0x00048EC4 }, /* char/nin21/motfm.dat */
                { lbl_1_rodata_2D6C, 0x40008818, 0, 0x000020E4 }, /* char/nin21/motrtoy.dat */
                { lbl_1_rodata_2D84, 0x4002D680, 0, 0x000171F0 }, /* char/nin21/motes.dat */
                { lbl_1_rodata_2D9C, 0x400937B4, 0, 0x0004E564 }, /* char/nin21/motem.dat */
                { lbl_1_rodata_2DB4, 0x40027844, 0, 0x00011304 }, /* char/nin21/motec.dat */
                { lbl_1_rodata_2DCC, 0x40084428, 0, 0x00048514 }, /* char/nin21/motpm.dat */
            },
            { /* Character 22 */
                { lbl_1_rodata_2DE4, 0x400176FC, 0, 0x0000FEA4 }, /* char/nin22/model0.dat */
                { lbl_1_rodata_2DFC, 0x4000F500, 0, 0x00009D94 }, /* char/nin22/model1.dat */
                { lbl_1_rodata_2C68, 0x4012453C, 0, 0x000A4390 }, /* char/nin21/motb.dat */
                { lbl_1_rodata_2C7C, 0x40082A20, 0, 0x000450B4 }, /* char/nin21/motr.dat */
                { lbl_1_rodata_2C90, 0x40110178, 0, 0x000931C8 }, /* char/nin21/motf.dat */
                { lbl_1_rodata_2CA4, 0x400A61F8, 0, 0x0005ABAC }, /* char/nin21/motp.dat */
                { lbl_1_rodata_2CB8, 0x40014210, 0, 0x00009180 }, /* char/nin21/motc.dat */
                { lbl_1_rodata_2CCC, 0x400BE25C, 0, 0x000631D8 }, /* char/nin21/mote.dat */
                { lbl_1_rodata_2CE0, 0x4004F674, 0, 0x0002E878 }, /* char/nin21/moto.dat */
                { lbl_1_rodata_2CF4, 0x400B3CE8, 0, 0x00061BE4 }, /* char/nin21/motbs.dat */
                { lbl_1_rodata_2D0C, 0x400DFDF0, 0, 0x0007AF30 }, /* char/nin21/motbt.dat */
                { lbl_1_rodata_2D24, 0x40058578, 0, 0x0002E368 }, /* char/nin21/motrt.dat */
                { lbl_1_rodata_2D3C, 0x40023878, 0, 0x00011438 }, /* char/nin21/motrm.dat */
                { lbl_1_rodata_2D54, 0x4009152C, 0, 0x00048EC4 }, /* char/nin21/motfm.dat */
                { lbl_1_rodata_2D6C, 0x40008818, 0, 0x000020E4 }, /* char/nin21/motrtoy.dat */
                { lbl_1_rodata_2D84, 0x4002D680, 0, 0x000171F0 }, /* char/nin21/motes.dat */
                { lbl_1_rodata_2D9C, 0x400937B4, 0, 0x0004E564 }, /* char/nin21/motem.dat */
                { lbl_1_rodata_2DB4, 0x40027844, 0, 0x00011304 }, /* char/nin21/motec.dat */
                { lbl_1_rodata_2DCC, 0x40084428, 0, 0x00048514 }, /* char/nin21/motpm.dat */
            },
            { /* Character 23 */
                { lbl_1_rodata_2E14, 0x400176FC, 0, 0x0000FEA4 }, /* char/nin23/model0.dat */
                { lbl_1_rodata_2E2C, 0x4000F500, 0, 0x00009D90 }, /* char/nin23/model1.dat */
                { lbl_1_rodata_2C68, 0x4012453C, 0, 0x000A4390 }, /* char/nin21/motb.dat */
                { lbl_1_rodata_2C7C, 0x40082A20, 0, 0x000450B4 }, /* char/nin21/motr.dat */
                { lbl_1_rodata_2C90, 0x40110178, 0, 0x000931C8 }, /* char/nin21/motf.dat */
                { lbl_1_rodata_2CA4, 0x400A61F8, 0, 0x0005ABAC }, /* char/nin21/motp.dat */
                { lbl_1_rodata_2CB8, 0x40014210, 0, 0x00009180 }, /* char/nin21/motc.dat */
                { lbl_1_rodata_2CCC, 0x400BE25C, 0, 0x000631D8 }, /* char/nin21/mote.dat */
                { lbl_1_rodata_2CE0, 0x4004F674, 0, 0x0002E878 }, /* char/nin21/moto.dat */
                { lbl_1_rodata_2CF4, 0x400B3CE8, 0, 0x00061BE4 }, /* char/nin21/motbs.dat */
                { lbl_1_rodata_2D0C, 0x400DFDF0, 0, 0x0007AF30 }, /* char/nin21/motbt.dat */
                { lbl_1_rodata_2D24, 0x40058578, 0, 0x0002E368 }, /* char/nin21/motrt.dat */
                { lbl_1_rodata_2D3C, 0x40023878, 0, 0x00011438 }, /* char/nin21/motrm.dat */
                { lbl_1_rodata_2D54, 0x4009152C, 0, 0x00048EC4 }, /* char/nin21/motfm.dat */
                { lbl_1_rodata_2D6C, 0x40008818, 0, 0x000020E4 }, /* char/nin21/motrtoy.dat */
                { lbl_1_rodata_2D84, 0x4002D680, 0, 0x000171F0 }, /* char/nin21/motes.dat */
                { lbl_1_rodata_2D9C, 0x400937B4, 0, 0x0004E564 }, /* char/nin21/motem.dat */
                { lbl_1_rodata_2DB4, 0x40027844, 0, 0x00011304 }, /* char/nin21/motec.dat */
                { lbl_1_rodata_2DCC, 0x40084428, 0, 0x00048514 }, /* char/nin21/motpm.dat */
            },
            { /* Character 24 */
                { lbl_1_rodata_2E44, 0x40011810, 0, 0x0000BAFC }, /* char/nin24/model0.dat */
                { lbl_1_rodata_2E5C, 0x4000BC80, 0, 0x00007764 }, /* char/nin24/model1.dat */
                { lbl_1_rodata_2E74, 0x4011C51C, 0, 0x000A1BA4 }, /* char/nin24/motb.dat */
                { lbl_1_rodata_2E88, 0x400732B8, 0, 0x000432D8 }, /* char/nin24/motr.dat */
                { lbl_1_rodata_2E9C, 0x400ECA2C, 0, 0x00083E64 }, /* char/nin24/motf.dat */
                { lbl_1_rodata_2EB0, 0x4009A664, 0, 0x00057A54 }, /* char/nin24/motp.dat */
                { lbl_1_rodata_2EC4, 0x4000DEF8, 0, 0x000066DC }, /* char/nin24/motc.dat */
                { lbl_1_rodata_2ED8, 0x400956A8, 0, 0x0004AAD8 }, /* char/nin24/mote.dat */
                { lbl_1_rodata_2EEC, 0x4009C7A4, 0, 0x0005C22C }, /* char/nin24/moto.dat */
                { lbl_1_rodata_2F00, 0x400AE2B0, 0, 0x000609E0 }, /* char/nin24/motbs.dat */
                { lbl_1_rodata_2F18, 0x400D85CC, 0, 0x00079608 }, /* char/nin24/motbt.dat */
                { lbl_1_rodata_2F30, 0x4004BE48, 0, 0x0002BA30 }, /* char/nin24/motrt.dat */
                { lbl_1_rodata_2F48, 0x4001A5AC, 0, 0x0000D794 }, /* char/nin24/motrm.dat */
                { lbl_1_rodata_2F60, 0x40090514, 0, 0x0004AA8C }, /* char/nin24/motfm.dat */
                { lbl_1_rodata_2F78, 0x40008818, 0, 0x000020E4 }, /* char/nin24/motrtoy.dat */
                { lbl_1_rodata_2F90, 0x400240C4, 0, 0x00011A08 }, /* char/nin24/motes.dat */
                { lbl_1_rodata_2FA8, 0x400735D8, 0, 0x0003972C }, /* char/nin24/motem.dat */
                { lbl_1_rodata_2FC0, 0x400201E4, 0, 0x0000E91C }, /* char/nin24/motec.dat */
                { lbl_1_rodata_2FD8, 0x40075470, 0, 0x00042EC8 }, /* char/nin24/motpm.dat */
            },
            { /* Character 25 */
                { lbl_1_rodata_2FF0, 0x40011810, 0, 0x0000BB1C }, /* char/nin25/model0.dat */
                { lbl_1_rodata_3008, 0x4000BC80, 0, 0x00007784 }, /* char/nin25/model1.dat */
                { lbl_1_rodata_2E74, 0x4011C51C, 0, 0x000A1BA4 }, /* char/nin24/motb.dat */
                { lbl_1_rodata_2E88, 0x400732B8, 0, 0x000432D8 }, /* char/nin24/motr.dat */
                { lbl_1_rodata_2E9C, 0x400ECA2C, 0, 0x00083E64 }, /* char/nin24/motf.dat */
                { lbl_1_rodata_2EB0, 0x4009A664, 0, 0x00057A54 }, /* char/nin24/motp.dat */
                { lbl_1_rodata_2EC4, 0x4000DEF8, 0, 0x000066DC }, /* char/nin24/motc.dat */
                { lbl_1_rodata_2ED8, 0x400956A8, 0, 0x0004AAD8 }, /* char/nin24/mote.dat */
                { lbl_1_rodata_2EEC, 0x4009C7A4, 0, 0x0005C22C }, /* char/nin24/moto.dat */
                { lbl_1_rodata_2F00, 0x400AE2B0, 0, 0x000609E0 }, /* char/nin24/motbs.dat */
                { lbl_1_rodata_2F18, 0x400D85CC, 0, 0x00079608 }, /* char/nin24/motbt.dat */
                { lbl_1_rodata_2F30, 0x4004BE48, 0, 0x0002BA30 }, /* char/nin24/motrt.dat */
                { lbl_1_rodata_2F48, 0x4001A5AC, 0, 0x0000D794 }, /* char/nin24/motrm.dat */
                { lbl_1_rodata_2F60, 0x40090514, 0, 0x0004AA8C }, /* char/nin24/motfm.dat */
                { lbl_1_rodata_2F78, 0x40008818, 0, 0x000020E4 }, /* char/nin24/motrtoy.dat */
                { lbl_1_rodata_2F90, 0x400240C4, 0, 0x00011A08 }, /* char/nin24/motes.dat */
                { lbl_1_rodata_2FA8, 0x400735D8, 0, 0x0003972C }, /* char/nin24/motem.dat */
                { lbl_1_rodata_2FC0, 0x400201E4, 0, 0x0000E91C }, /* char/nin24/motec.dat */
                { lbl_1_rodata_2FD8, 0x40075470, 0, 0x00042EC8 }, /* char/nin24/motpm.dat */
            },
            { /* Character 26 */
                { lbl_1_rodata_3020, 0x40011810, 0, 0x0000BB48 }, /* char/nin26/model0.dat */
                { lbl_1_rodata_3038, 0x4000BC80, 0, 0x000077B0 }, /* char/nin26/model1.dat */
                { lbl_1_rodata_2E74, 0x4011C51C, 0, 0x000A1BA4 }, /* char/nin24/motb.dat */
                { lbl_1_rodata_2E88, 0x400732B8, 0, 0x000432D8 }, /* char/nin24/motr.dat */
                { lbl_1_rodata_2E9C, 0x400ECA2C, 0, 0x00083E64 }, /* char/nin24/motf.dat */
                { lbl_1_rodata_2EB0, 0x4009A664, 0, 0x00057A54 }, /* char/nin24/motp.dat */
                { lbl_1_rodata_2EC4, 0x4000DEF8, 0, 0x000066DC }, /* char/nin24/motc.dat */
                { lbl_1_rodata_2ED8, 0x400956A8, 0, 0x0004AAD8 }, /* char/nin24/mote.dat */
                { lbl_1_rodata_2EEC, 0x4009C7A4, 0, 0x0005C22C }, /* char/nin24/moto.dat */
                { lbl_1_rodata_2F00, 0x400AE2B0, 0, 0x000609E0 }, /* char/nin24/motbs.dat */
                { lbl_1_rodata_2F18, 0x400D85CC, 0, 0x00079608 }, /* char/nin24/motbt.dat */
                { lbl_1_rodata_2F30, 0x4004BE48, 0, 0x0002BA30 }, /* char/nin24/motrt.dat */
                { lbl_1_rodata_2F48, 0x4001A5AC, 0, 0x0000D794 }, /* char/nin24/motrm.dat */
                { lbl_1_rodata_2F60, 0x40090514, 0, 0x0004AA8C }, /* char/nin24/motfm.dat */
                { lbl_1_rodata_2F78, 0x40008818, 0, 0x000020E4 }, /* char/nin24/motrtoy.dat */
                { lbl_1_rodata_2F90, 0x400240C4, 0, 0x00011A08 }, /* char/nin24/motes.dat */
                { lbl_1_rodata_2FA8, 0x400735D8, 0, 0x0003972C }, /* char/nin24/motem.dat */
                { lbl_1_rodata_2FC0, 0x400201E4, 0, 0x0000E91C }, /* char/nin24/motec.dat */
                { lbl_1_rodata_2FD8, 0x40075470, 0, 0x00042EC8 }, /* char/nin24/motpm.dat */
            },
            { /* Character 27 */
                { lbl_1_rodata_3050, 0x4001A71C, 0, 0x0001128C }, /* char/nin27/model0.dat */
                { lbl_1_rodata_3068, 0x4000F8E0, 0, 0x000098E4 }, /* char/nin27/model1.dat */
                { lbl_1_rodata_3080, 0x400D9004, 0, 0x0007DC34 }, /* char/nin27/motb.dat */
                { lbl_1_rodata_3094, 0x4005828C, 0, 0x000318E8 }, /* char/nin27/motr.dat */
                { lbl_1_rodata_30A8, 0x400E77C8, 0, 0x00084D44 }, /* char/nin27/motf.dat */
                { lbl_1_rodata_30BC, 0x40071294, 0, 0x0003E188 }, /* char/nin27/motp.dat */
                { lbl_1_rodata_30D0, 0x40011370, 0, 0x00008FA8 }, /* char/nin27/motc.dat */
                { lbl_1_rodata_30E4, 0x40077E54, 0, 0x0003C340 }, /* char/nin27/mote.dat */
                { lbl_1_rodata_30F8, 0x400336E0, 0, 0x0001FB54 }, /* char/nin27/moto.dat */
                { lbl_1_rodata_310C, 0x40089DEC, 0, 0x0004C700 }, /* char/nin27/motbs.dat */
                { lbl_1_rodata_3124, 0x400B74D8, 0, 0x00069C9C }, /* char/nin27/motbt.dat */
                { lbl_1_rodata_313C, 0x4003EDC8, 0, 0x00021E78 }, /* char/nin27/motrt.dat */
                { lbl_1_rodata_3154, 0x4001D924, 0, 0x0000E02C }, /* char/nin27/motrm.dat */
                { lbl_1_rodata_316C, 0x40084518, 0, 0x0004750C }, /* char/nin27/motfm.dat */
                { lbl_1_rodata_3184, 0x40008818, 0, 0x000020E4 }, /* char/nin27/motrtoy.dat */
                { lbl_1_rodata_319C, 0x40020AD0, 0, 0x0000F47C }, /* char/nin27/motes.dat */
                { lbl_1_rodata_31B4, 0x4005013C, 0, 0x000274E4 }, /* char/nin27/motem.dat */
                { lbl_1_rodata_31CC, 0x40021F9C, 0, 0x0000FB58 }, /* char/nin27/motec.dat */
                { lbl_1_rodata_31E4, 0x4005E514, 0, 0x00033954 }, /* char/nin27/motpm.dat */
            },
            { /* Character 28 */
                { lbl_1_rodata_31FC, 0x4001CE58, 0, 0x000132DC }, /* char/nin28/model0.dat */
                { lbl_1_rodata_3214, 0x4000FE80, 0, 0x0000A0FC }, /* char/nin28/model1.dat */
                { lbl_1_rodata_322C, 0x400F38AC, 0, 0x000848BC }, /* char/nin28/motb.dat */
                { lbl_1_rodata_3240, 0x4006DC14, 0, 0x0003DA58 }, /* char/nin28/motr.dat */
                { lbl_1_rodata_3254, 0x401076B0, 0, 0x00097430 }, /* char/nin28/motf.dat */
                { lbl_1_rodata_3268, 0x40089EA0, 0, 0x0004D280 }, /* char/nin28/motp.dat */
                { lbl_1_rodata_327C, 0x400141B4, 0, 0x00009724 }, /* char/nin28/motc.dat */
                { lbl_1_rodata_3290, 0x4009A9F4, 0, 0x0004C6B4 }, /* char/nin28/mote.dat */
                { lbl_1_rodata_32A4, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin28/moto.dat */
                { lbl_1_rodata_32B8, 0x400A0788, 0, 0x00056398 }, /* char/nin28/motbs.dat */
                { lbl_1_rodata_32D0, 0x400C9238, 0, 0x0006CF14 }, /* char/nin28/motbt.dat */
                { lbl_1_rodata_32E8, 0x40055184, 0, 0x000303B4 }, /* char/nin28/motrt.dat */
                { lbl_1_rodata_3300, 0x40027E0C, 0, 0x000144D4 }, /* char/nin28/motrm.dat */
                { lbl_1_rodata_3318, 0x4009E0C0, 0, 0x00055EF0 }, /* char/nin28/motfm.dat */
                { lbl_1_rodata_3330, 0x40008818, 0, 0x000020E4 }, /* char/nin28/motrtoy.dat */
                { lbl_1_rodata_3348, 0x4002CAC0, 0, 0x00015C1C }, /* char/nin28/motes.dat */
                { lbl_1_rodata_3360, 0x4006D92C, 0, 0x00035D1C }, /* char/nin28/motem.dat */
                { lbl_1_rodata_3378, 0x40026AA8, 0, 0x00010FC8 }, /* char/nin28/motec.dat */
                { lbl_1_rodata_3390, 0x40070630, 0, 0x0003F0AC }, /* char/nin28/motpm.dat */
            },
            { /* Character 29 */
                { lbl_1_rodata_33A8, 0x400195B0, 0, 0x0000F9DC }, /* char/nin29/model0.dat */
                { lbl_1_rodata_33C0, 0x4000E380, 0, 0x0000961C }, /* char/nin29/model1.dat */
                { lbl_1_rodata_1F08, 0x400EF6F4, 0, 0x00087E20 }, /* char/nin13/motb.dat */
                { lbl_1_rodata_1F1C, 0x40072704, 0, 0x000451F4 }, /* char/nin13/motr.dat */
                { lbl_1_rodata_1F30, 0x400EBFF4, 0, 0x00087764 }, /* char/nin13/motf.dat */
                { lbl_1_rodata_1F44, 0x40089EA0, 0, 0x00052F04 }, /* char/nin13/motp.dat */
                { lbl_1_rodata_1F58, 0x400141B4, 0, 0x0000A2C8 }, /* char/nin13/motc.dat */
                { lbl_1_rodata_1F6C, 0x40094FF8, 0, 0x0004F18C }, /* char/nin13/mote.dat */
                { lbl_1_rodata_1F80, 0x400336E0, 0, 0x0001FB54 }, /* char/nin13/moto.dat */
                { lbl_1_rodata_1F94, 0x4009616C, 0, 0x00052220 }, /* char/nin13/motbs.dat */
                { lbl_1_rodata_1FAC, 0x400C5080, 0, 0x0006ED60 }, /* char/nin13/motbt.dat */
                { lbl_1_rodata_1FC4, 0x4005176C, 0, 0x00030F20 }, /* char/nin13/motrt.dat */
                { lbl_1_rodata_1FDC, 0x4001DED8, 0, 0x0000F9A0 }, /* char/nin13/motrm.dat */
                { lbl_1_rodata_1FF4, 0x40098430, 0, 0x00052CC8 }, /* char/nin13/motfm.dat */
                { lbl_1_rodata_200C, 0x40008818, 0, 0x000020E4 }, /* char/nin13/motrtoy.dat */
                { lbl_1_rodata_2024, 0x40024050, 0, 0x00012908 }, /* char/nin13/motes.dat */
                { lbl_1_rodata_203C, 0x4006A1CC, 0, 0x00038C18 }, /* char/nin13/motem.dat */
                { lbl_1_rodata_2054, 0x40026AA8, 0, 0x00011794 }, /* char/nin13/motec.dat */
                { lbl_1_rodata_206C, 0x40070630, 0, 0x000434F4 }, /* char/nin13/motpm.dat */
            },
            { /* Character 30 */
                { lbl_1_rodata_33D8, 0x400195B0, 0, 0x0000F9BC }, /* char/nin30/model0.dat */
                { lbl_1_rodata_33F0, 0x4000E380, 0, 0x00009368 }, /* char/nin30/model1.dat */
                { lbl_1_rodata_1F08, 0x400EF6F4, 0, 0x00087E20 }, /* char/nin13/motb.dat */
                { lbl_1_rodata_1F1C, 0x40072704, 0, 0x000451F4 }, /* char/nin13/motr.dat */
                { lbl_1_rodata_1F30, 0x400EBFF4, 0, 0x00087764 }, /* char/nin13/motf.dat */
                { lbl_1_rodata_1F44, 0x40089EA0, 0, 0x00052F04 }, /* char/nin13/motp.dat */
                { lbl_1_rodata_1F58, 0x400141B4, 0, 0x0000A2C8 }, /* char/nin13/motc.dat */
                { lbl_1_rodata_1F6C, 0x40094FF8, 0, 0x0004F18C }, /* char/nin13/mote.dat */
                { lbl_1_rodata_1F80, 0x400336E0, 0, 0x0001FB54 }, /* char/nin13/moto.dat */
                { lbl_1_rodata_1F94, 0x4009616C, 0, 0x00052220 }, /* char/nin13/motbs.dat */
                { lbl_1_rodata_1FAC, 0x400C5080, 0, 0x0006ED60 }, /* char/nin13/motbt.dat */
                { lbl_1_rodata_1FC4, 0x4005176C, 0, 0x00030F20 }, /* char/nin13/motrt.dat */
                { lbl_1_rodata_1FDC, 0x4001DED8, 0, 0x0000F9A0 }, /* char/nin13/motrm.dat */
                { lbl_1_rodata_1FF4, 0x40098430, 0, 0x00052CC8 }, /* char/nin13/motfm.dat */
                { lbl_1_rodata_200C, 0x40008818, 0, 0x000020E4 }, /* char/nin13/motrtoy.dat */
                { lbl_1_rodata_2024, 0x40024050, 0, 0x00012908 }, /* char/nin13/motes.dat */
                { lbl_1_rodata_203C, 0x4006A1CC, 0, 0x00038C18 }, /* char/nin13/motem.dat */
                { lbl_1_rodata_2054, 0x40026AA8, 0, 0x00011794 }, /* char/nin13/motec.dat */
                { lbl_1_rodata_206C, 0x40070630, 0, 0x000434F4 }, /* char/nin13/motpm.dat */
            },
            { /* Character 31 */
                { lbl_1_rodata_3408, 0x400195B0, 0, 0x0000F8B0 }, /* char/nin31/model0.dat */
                { lbl_1_rodata_3420, 0x4000E380, 0, 0x0000926C }, /* char/nin31/model1.dat */
                { lbl_1_rodata_1F08, 0x400EF6F4, 0, 0x00087E20 }, /* char/nin13/motb.dat */
                { lbl_1_rodata_1F1C, 0x40072704, 0, 0x000451F4 }, /* char/nin13/motr.dat */
                { lbl_1_rodata_1F30, 0x400EBFF4, 0, 0x00087764 }, /* char/nin13/motf.dat */
                { lbl_1_rodata_1F44, 0x40089EA0, 0, 0x00052F04 }, /* char/nin13/motp.dat */
                { lbl_1_rodata_1F58, 0x400141B4, 0, 0x0000A2C8 }, /* char/nin13/motc.dat */
                { lbl_1_rodata_1F6C, 0x40094FF8, 0, 0x0004F18C }, /* char/nin13/mote.dat */
                { lbl_1_rodata_1F80, 0x400336E0, 0, 0x0001FB54 }, /* char/nin13/moto.dat */
                { lbl_1_rodata_1F94, 0x4009616C, 0, 0x00052220 }, /* char/nin13/motbs.dat */
                { lbl_1_rodata_1FAC, 0x400C5080, 0, 0x0006ED60 }, /* char/nin13/motbt.dat */
                { lbl_1_rodata_1FC4, 0x4005176C, 0, 0x00030F20 }, /* char/nin13/motrt.dat */
                { lbl_1_rodata_1FDC, 0x4001DED8, 0, 0x0000F9A0 }, /* char/nin13/motrm.dat */
                { lbl_1_rodata_1FF4, 0x40098430, 0, 0x00052CC8 }, /* char/nin13/motfm.dat */
                { lbl_1_rodata_200C, 0x40008818, 0, 0x000020E4 }, /* char/nin13/motrtoy.dat */
                { lbl_1_rodata_2024, 0x40024050, 0, 0x00012908 }, /* char/nin13/motes.dat */
                { lbl_1_rodata_203C, 0x4006A1CC, 0, 0x00038C18 }, /* char/nin13/motem.dat */
                { lbl_1_rodata_2054, 0x40026AA8, 0, 0x00011794 }, /* char/nin13/motec.dat */
                { lbl_1_rodata_206C, 0x40070630, 0, 0x000434F4 }, /* char/nin13/motpm.dat */
            },
            { /* Character 32 */
                { lbl_1_rodata_3438, 0x400195B0, 0, 0x0000F8B0 }, /* char/nin32/model0.dat */
                { lbl_1_rodata_3450, 0x4000E380, 0, 0x00009278 }, /* char/nin32/model1.dat */
                { lbl_1_rodata_1F08, 0x400EF6F4, 0, 0x00087E20 }, /* char/nin13/motb.dat */
                { lbl_1_rodata_1F1C, 0x40072704, 0, 0x000451F4 }, /* char/nin13/motr.dat */
                { lbl_1_rodata_1F30, 0x400EBFF4, 0, 0x00087764 }, /* char/nin13/motf.dat */
                { lbl_1_rodata_1F44, 0x40089EA0, 0, 0x00052F04 }, /* char/nin13/motp.dat */
                { lbl_1_rodata_1F58, 0x400141B4, 0, 0x0000A2C8 }, /* char/nin13/motc.dat */
                { lbl_1_rodata_1F6C, 0x40094FF8, 0, 0x0004F18C }, /* char/nin13/mote.dat */
                { lbl_1_rodata_1F80, 0x400336E0, 0, 0x0001FB54 }, /* char/nin13/moto.dat */
                { lbl_1_rodata_1F94, 0x4009616C, 0, 0x00052220 }, /* char/nin13/motbs.dat */
                { lbl_1_rodata_1FAC, 0x400C5080, 0, 0x0006ED60 }, /* char/nin13/motbt.dat */
                { lbl_1_rodata_1FC4, 0x4005176C, 0, 0x00030F20 }, /* char/nin13/motrt.dat */
                { lbl_1_rodata_1FDC, 0x4001DED8, 0, 0x0000F9A0 }, /* char/nin13/motrm.dat */
                { lbl_1_rodata_1FF4, 0x40098430, 0, 0x00052CC8 }, /* char/nin13/motfm.dat */
                { lbl_1_rodata_200C, 0x40008818, 0, 0x000020E4 }, /* char/nin13/motrtoy.dat */
                { lbl_1_rodata_2024, 0x40024050, 0, 0x00012908 }, /* char/nin13/motes.dat */
                { lbl_1_rodata_203C, 0x4006A1CC, 0, 0x00038C18 }, /* char/nin13/motem.dat */
                { lbl_1_rodata_2054, 0x40026AA8, 0, 0x00011794 }, /* char/nin13/motec.dat */
                { lbl_1_rodata_206C, 0x40070630, 0, 0x000434F4 }, /* char/nin13/motpm.dat */
            },
            { /* Character 33 */
                { lbl_1_rodata_3468, 0x400150EC, 0, 0x0000DD9C }, /* char/nin33/model0.dat */
                { lbl_1_rodata_3480, 0x4000F000, 0, 0x00009BF8 }, /* char/nin33/model1.dat */
                { lbl_1_rodata_3498, 0x400EFFB8, 0, 0x0008D04C }, /* char/nin33/motb.dat */
                { lbl_1_rodata_34AC, 0x4006C0A4, 0, 0x0004229C }, /* char/nin33/motr.dat */
                { lbl_1_rodata_34C0, 0x401017BC, 0, 0x0009B64C }, /* char/nin33/motf.dat */
                { lbl_1_rodata_34D4, 0x40090558, 0, 0x00058584 }, /* char/nin33/motp.dat */
                { lbl_1_rodata_34E8, 0x4000FC10, 0, 0x00008628 }, /* char/nin33/motc.dat */
                { lbl_1_rodata_34FC, 0x400A5928, 0, 0x0005A998 }, /* char/nin33/mote.dat */
                { lbl_1_rodata_3510, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin33/moto.dat */
                { lbl_1_rodata_3524, 0x40091AB4, 0, 0x000547C8 }, /* char/nin33/motbs.dat */
                { lbl_1_rodata_353C, 0x400C424C, 0, 0x00072464 }, /* char/nin33/motbt.dat */
                { lbl_1_rodata_3554, 0x4004C1F0, 0, 0x0002ED08 }, /* char/nin33/motrt.dat */
                { lbl_1_rodata_356C, 0x40021FE8, 0, 0x00012E2C }, /* char/nin33/motrm.dat */
                { lbl_1_rodata_3584, 0x400A2334, 0, 0x0005C0D0 }, /* char/nin33/motfm.dat */
                { lbl_1_rodata_359C, 0x40008818, 0, 0x000020E4 }, /* char/nin33/motrtoy.dat */
                { lbl_1_rodata_35B4, 0x4002E9C8, 0, 0x00019388 }, /* char/nin33/motes.dat */
                { lbl_1_rodata_35CC, 0x40077034, 0, 0x0004100C }, /* char/nin33/motem.dat */
                { lbl_1_rodata_35E4, 0x400278B8, 0, 0x00012EBC }, /* char/nin33/motec.dat */
                { lbl_1_rodata_35FC, 0x40075074, 0, 0x000467B0 }, /* char/nin33/motpm.dat */
            },
            { /* Character 34 */
                { lbl_1_rodata_3614, 0x400150EC, 0, 0x0000DD6C }, /* char/nin34/model0.dat */
                { lbl_1_rodata_362C, 0x4000F000, 0, 0x00009BCC }, /* char/nin34/model1.dat */
                { lbl_1_rodata_3498, 0x400EFFB8, 0, 0x0008D04C }, /* char/nin33/motb.dat */
                { lbl_1_rodata_34AC, 0x4006C0A4, 0, 0x0004229C }, /* char/nin33/motr.dat */
                { lbl_1_rodata_34C0, 0x401017BC, 0, 0x0009B64C }, /* char/nin33/motf.dat */
                { lbl_1_rodata_34D4, 0x40090558, 0, 0x00058584 }, /* char/nin33/motp.dat */
                { lbl_1_rodata_34E8, 0x4000FC10, 0, 0x00008628 }, /* char/nin33/motc.dat */
                { lbl_1_rodata_34FC, 0x400A5928, 0, 0x0005A998 }, /* char/nin33/mote.dat */
                { lbl_1_rodata_3510, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin33/moto.dat */
                { lbl_1_rodata_3524, 0x40091AB4, 0, 0x000547C8 }, /* char/nin33/motbs.dat */
                { lbl_1_rodata_353C, 0x400C424C, 0, 0x00072464 }, /* char/nin33/motbt.dat */
                { lbl_1_rodata_3554, 0x4004C1F0, 0, 0x0002ED08 }, /* char/nin33/motrt.dat */
                { lbl_1_rodata_356C, 0x40021FE8, 0, 0x00012E2C }, /* char/nin33/motrm.dat */
                { lbl_1_rodata_3584, 0x400A2334, 0, 0x0005C0D0 }, /* char/nin33/motfm.dat */
                { lbl_1_rodata_359C, 0x40008818, 0, 0x000020E4 }, /* char/nin33/motrtoy.dat */
                { lbl_1_rodata_35B4, 0x4002E9C8, 0, 0x00019388 }, /* char/nin33/motes.dat */
                { lbl_1_rodata_35CC, 0x40077034, 0, 0x0004100C }, /* char/nin33/motem.dat */
                { lbl_1_rodata_35E4, 0x400278B8, 0, 0x00012EBC }, /* char/nin33/motec.dat */
                { lbl_1_rodata_35FC, 0x40075074, 0, 0x000467B0 }, /* char/nin33/motpm.dat */
            },
            { /* Character 35 */
                { lbl_1_rodata_3644, 0x400150EC, 0, 0x0000DD50 }, /* char/nin35/model0.dat */
                { lbl_1_rodata_365C, 0x4000F000, 0, 0x00009BAC }, /* char/nin35/model1.dat */
                { lbl_1_rodata_3498, 0x400EFFB8, 0, 0x0008D04C }, /* char/nin33/motb.dat */
                { lbl_1_rodata_34AC, 0x4006C0A4, 0, 0x0004229C }, /* char/nin33/motr.dat */
                { lbl_1_rodata_34C0, 0x401017BC, 0, 0x0009B64C }, /* char/nin33/motf.dat */
                { lbl_1_rodata_34D4, 0x40090558, 0, 0x00058584 }, /* char/nin33/motp.dat */
                { lbl_1_rodata_34E8, 0x4000FC10, 0, 0x00008628 }, /* char/nin33/motc.dat */
                { lbl_1_rodata_34FC, 0x400A5928, 0, 0x0005A998 }, /* char/nin33/mote.dat */
                { lbl_1_rodata_3510, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin33/moto.dat */
                { lbl_1_rodata_3524, 0x40091AB4, 0, 0x000547C8 }, /* char/nin33/motbs.dat */
                { lbl_1_rodata_353C, 0x400C424C, 0, 0x00072464 }, /* char/nin33/motbt.dat */
                { lbl_1_rodata_3554, 0x4004C1F0, 0, 0x0002ED08 }, /* char/nin33/motrt.dat */
                { lbl_1_rodata_356C, 0x40021FE8, 0, 0x00012E2C }, /* char/nin33/motrm.dat */
                { lbl_1_rodata_3584, 0x400A2334, 0, 0x0005C0D0 }, /* char/nin33/motfm.dat */
                { lbl_1_rodata_359C, 0x40008818, 0, 0x000020E4 }, /* char/nin33/motrtoy.dat */
                { lbl_1_rodata_35B4, 0x4002E9C8, 0, 0x00019388 }, /* char/nin33/motes.dat */
                { lbl_1_rodata_35CC, 0x40077034, 0, 0x0004100C }, /* char/nin33/motem.dat */
                { lbl_1_rodata_35E4, 0x400278B8, 0, 0x00012EBC }, /* char/nin33/motec.dat */
                { lbl_1_rodata_35FC, 0x40075074, 0, 0x000467B0 }, /* char/nin33/motpm.dat */
            },
            { /* Character 36 */
                { lbl_1_rodata_3674, 0x400150EC, 0, 0x0000DE80 }, /* char/nin36/model0.dat */
                { lbl_1_rodata_368C, 0x4000F000, 0, 0x00009CDC }, /* char/nin36/model1.dat */
                { lbl_1_rodata_3498, 0x400EFFB8, 0, 0x0008D04C }, /* char/nin33/motb.dat */
                { lbl_1_rodata_34AC, 0x4006C0A4, 0, 0x0004229C }, /* char/nin33/motr.dat */
                { lbl_1_rodata_34C0, 0x401017BC, 0, 0x0009B64C }, /* char/nin33/motf.dat */
                { lbl_1_rodata_34D4, 0x40090558, 0, 0x00058584 }, /* char/nin33/motp.dat */
                { lbl_1_rodata_34E8, 0x4000FC10, 0, 0x00008628 }, /* char/nin33/motc.dat */
                { lbl_1_rodata_34FC, 0x400A5928, 0, 0x0005A998 }, /* char/nin33/mote.dat */
                { lbl_1_rodata_3510, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin33/moto.dat */
                { lbl_1_rodata_3524, 0x40091AB4, 0, 0x000547C8 }, /* char/nin33/motbs.dat */
                { lbl_1_rodata_353C, 0x400C424C, 0, 0x00072464 }, /* char/nin33/motbt.dat */
                { lbl_1_rodata_3554, 0x4004C1F0, 0, 0x0002ED08 }, /* char/nin33/motrt.dat */
                { lbl_1_rodata_356C, 0x40021FE8, 0, 0x00012E2C }, /* char/nin33/motrm.dat */
                { lbl_1_rodata_3584, 0x400A2334, 0, 0x0005C0D0 }, /* char/nin33/motfm.dat */
                { lbl_1_rodata_359C, 0x40008818, 0, 0x000020E4 }, /* char/nin33/motrtoy.dat */
                { lbl_1_rodata_35B4, 0x4002E9C8, 0, 0x00019388 }, /* char/nin33/motes.dat */
                { lbl_1_rodata_35CC, 0x40077034, 0, 0x0004100C }, /* char/nin33/motem.dat */
                { lbl_1_rodata_35E4, 0x400278B8, 0, 0x00012EBC }, /* char/nin33/motec.dat */
                { lbl_1_rodata_35FC, 0x40075074, 0, 0x000467B0 }, /* char/nin33/motpm.dat */
            },
            { /* Character 37 */
                { lbl_1_rodata_36A4, 0x40017300, 0, 0x0000F260 }, /* char/nin37/model0.dat */
                { lbl_1_rodata_36BC, 0x40011D40, 0, 0x0000AED0 }, /* char/nin37/model1.dat */
                { lbl_1_rodata_36D4, 0x4016C2F8, 0, 0x0009905C }, /* char/nin37/motb.dat */
                { lbl_1_rodata_36E8, 0x4009E950, 0, 0x00044F2C }, /* char/nin37/motr.dat */
                { lbl_1_rodata_36FC, 0x40132D08, 0, 0x000896B4 }, /* char/nin37/motf.dat */
                { lbl_1_rodata_3710, 0x400B28B8, 0, 0x00051A74 }, /* char/nin37/motp.dat */
                { lbl_1_rodata_3724, 0x40019014, 0, 0x0000AF08 }, /* char/nin37/motc.dat */
                { lbl_1_rodata_3738, 0x400B1238, 0, 0x00046194 }, /* char/nin37/mote.dat */
                { lbl_1_rodata_374C, 0x4009C9B8, 0, 0x0005C2D0 }, /* char/nin37/moto.dat */
                { lbl_1_rodata_3760, 0x400DBF84, 0, 0x00059B44 }, /* char/nin37/motbs.dat */
                { lbl_1_rodata_3778, 0x401286C4, 0, 0x00078570 }, /* char/nin37/motbt.dat */
                { lbl_1_rodata_3790, 0x4007973C, 0, 0x0003346C }, /* char/nin37/motrt.dat */
                { lbl_1_rodata_37A8, 0x40031838, 0, 0x000141E8 }, /* char/nin37/motrm.dat */
                { lbl_1_rodata_37C0, 0x400C2CC0, 0, 0x000536A8 }, /* char/nin37/motfm.dat */
                { lbl_1_rodata_37D8, 0x40008818, 0, 0x000020E4 }, /* char/nin37/motrtoy.dat */
                { lbl_1_rodata_37F0, 0x40034FAC, 0, 0x00014150 }, /* char/nin37/motes.dat */
                { lbl_1_rodata_3808, 0x400943AC, 0, 0x0003BBA8 }, /* char/nin37/motem.dat */
                { lbl_1_rodata_3820, 0x40017890, 0, 0x0000812C }, /* char/nin37/motec.dat */
                { lbl_1_rodata_3838, 0x400AE4E8, 0, 0x0004F564 }, /* char/nin37/motpm.dat */
            },
            { /* Character 38 */
                { lbl_1_rodata_3850, 0x400196C0, 0, 0x000126C0 }, /* char/nin38/model0.dat */
                { lbl_1_rodata_3868, 0x40010B60, 0, 0x0000B3F4 }, /* char/nin38/model1.dat */
                { lbl_1_rodata_3880, 0x401469B0, 0, 0x000B5088 }, /* char/nin38/motb.dat */
                { lbl_1_rodata_3894, 0x400A7004, 0, 0x0005C5E4 }, /* char/nin38/motr.dat */
                { lbl_1_rodata_38A8, 0x4012F150, 0, 0x000A76AC }, /* char/nin38/motf.dat */
                { lbl_1_rodata_38BC, 0x400CD6A4, 0, 0x00077B20 }, /* char/nin38/motp.dat */
                { lbl_1_rodata_38D0, 0x400159C8, 0, 0x00008A78 }, /* char/nin38/motc.dat */
                { lbl_1_rodata_38E4, 0x400C3D8C, 0, 0x00063808 }, /* char/nin38/mote.dat */
                { lbl_1_rodata_38F8, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin38/moto.dat */
                { lbl_1_rodata_390C, 0x400CD4AC, 0, 0x0006EFF0 }, /* char/nin38/motbs.dat */
                { lbl_1_rodata_3924, 0x400FC938, 0, 0x00089CE4 }, /* char/nin38/motbt.dat */
                { lbl_1_rodata_393C, 0x40076214, 0, 0x000414C8 }, /* char/nin38/motrt.dat */
                { lbl_1_rodata_3954, 0x40023D98, 0, 0x00012730 }, /* char/nin38/motrm.dat */
                { lbl_1_rodata_396C, 0x400B5CE8, 0, 0x0005F11C }, /* char/nin38/motfm.dat */
                { lbl_1_rodata_3984, 0x40008818, 0, 0x000020E4 }, /* char/nin38/motrtoy.dat */
                { lbl_1_rodata_399C, 0x4002B1B0, 0, 0x00017084 }, /* char/nin38/motes.dat */
                { lbl_1_rodata_39B4, 0x40096400, 0, 0x0004CF34 }, /* char/nin38/motem.dat */
                { lbl_1_rodata_39CC, 0x40028124, 0, 0x00011734 }, /* char/nin38/motec.dat */
                { lbl_1_rodata_39E4, 0x4009A71C, 0, 0x0005935C }, /* char/nin38/motpm.dat */
            },
            { /* Character 39 */
                { lbl_1_rodata_39FC, 0x4001F27C, 0, 0x000154D0 }, /* char/nin39/model0.dat */
                { lbl_1_rodata_3A14, 0x40012B00, 0, 0x0000C0A4 }, /* char/nin39/model1.dat */
                { lbl_1_rodata_3A2C, 0x401041C0, 0, 0x000A9E48 }, /* char/nin39/motb.dat */
                { lbl_1_rodata_3A40, 0x4006D470, 0, 0x00044114 }, /* char/nin39/motr.dat */
                { lbl_1_rodata_3A54, 0x4010B85C, 0, 0x000A4514 }, /* char/nin39/motf.dat */
                { lbl_1_rodata_3A68, 0x4009F540, 0, 0x0006531C }, /* char/nin39/motp.dat */
                { lbl_1_rodata_3A7C, 0x40011B3C, 0, 0x000098E8 }, /* char/nin39/motc.dat */
                { lbl_1_rodata_3A90, 0x400A65DC, 0, 0x00066AD4 }, /* char/nin39/mote.dat */
                { lbl_1_rodata_3AA4, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin39/moto.dat */
                { lbl_1_rodata_3AB8, 0x400A0A34, 0, 0x00067B98 }, /* char/nin39/motbs.dat */
                { lbl_1_rodata_3AD0, 0x400D7318, 0, 0x0008B49C }, /* char/nin39/motbt.dat */
                { lbl_1_rodata_3AE8, 0x4004E644, 0, 0x0002F990 }, /* char/nin39/motrt.dat */
                { lbl_1_rodata_3B00, 0x40023494, 0, 0x00013660 }, /* char/nin39/motrm.dat */
                { lbl_1_rodata_3B18, 0x400967E0, 0, 0x00056794 }, /* char/nin39/motfm.dat */
                { lbl_1_rodata_3B30, 0x40008818, 0, 0x000020E4 }, /* char/nin39/motrtoy.dat */
                { lbl_1_rodata_3B48, 0x4002CADC, 0, 0x00018AF8 }, /* char/nin39/motes.dat */
                { lbl_1_rodata_3B60, 0x4007BB38, 0, 0x0004AE10 }, /* char/nin39/motem.dat */
                { lbl_1_rodata_3B78, 0x40022A98, 0, 0x00013AA4 }, /* char/nin39/motec.dat */
                { lbl_1_rodata_3B90, 0x40081590, 0, 0x00051810 }, /* char/nin39/motpm.dat */
            },
            { /* Character 40 */
                { lbl_1_rodata_3BA8, 0x400118C8, 0, 0x0000D7B8 }, /* char/nin40/model0.dat */
                { lbl_1_rodata_3BC0, 0x40007C20, 0, 0x000052E8 }, /* char/nin40/model1.dat */
                { lbl_1_rodata_3BD8, 0x4010B7D8, 0, 0x00087980 }, /* char/nin40/motb.dat */
                { lbl_1_rodata_3BEC, 0x40074414, 0, 0x0003C1CC }, /* char/nin40/motr.dat */
                { lbl_1_rodata_3C00, 0x40120094, 0, 0x0009206C }, /* char/nin40/motf.dat */
                { lbl_1_rodata_3C14, 0x400A5EBC, 0, 0x00053990 }, /* char/nin40/motp.dat */
                { lbl_1_rodata_3C28, 0x40010618, 0, 0x00007A0C }, /* char/nin40/motc.dat */
                { lbl_1_rodata_3C3C, 0x400A163D, 0, 0x0004B0B8 }, /* char/nin40/mote.dat */
                { lbl_1_rodata_3C50, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin40/moto.dat */
                { lbl_1_rodata_3C64, 0x400A4308, 0, 0x00051EFC }, /* char/nin40/motbs.dat */
                { lbl_1_rodata_3C7C, 0x400D5F64, 0, 0x0006BD0C }, /* char/nin40/motbt.dat */
                { lbl_1_rodata_3C94, 0x40054A7C, 0, 0x0002BA10 }, /* char/nin40/motrt.dat */
                { lbl_1_rodata_3CAC, 0x400224B8, 0, 0x000109F4 }, /* char/nin40/motrm.dat */
                { lbl_1_rodata_3CC4, 0x400C11B0, 0, 0x0005E198 }, /* char/nin40/motfm.dat */
                { lbl_1_rodata_3CDC, 0x40008818, 0, 0x000020E4 }, /* char/nin40/motrtoy.dat */
                { lbl_1_rodata_3CF4, 0x4002F914, 0, 0x00015D64 }, /* char/nin40/motes.dat */
                { lbl_1_rodata_3D0C, 0x40074258, 0, 0x0003581C }, /* char/nin40/motem.dat */
                { lbl_1_rodata_3D24, 0x40024291, 0, 0x0000F6F4 }, /* char/nin40/motec.dat */
                { lbl_1_rodata_3D3C, 0x40084644, 0, 0x00041AB0 }, /* char/nin40/motpm.dat */
            },
            { /* Character 41 */
                { lbl_1_rodata_3D54, 0x40018028, 0, 0x00012FD0 }, /* char/nin41/model0.dat */
                { lbl_1_rodata_3D6C, 0x4000A1E0, 0, 0x00006CCC }, /* char/nin41/model1.dat */
                { lbl_1_rodata_3D84, 0x4011D304, 0, 0x0009DFAC }, /* char/nin41/motb.dat */
                { lbl_1_rodata_3D98, 0x4008971C, 0, 0x0004FFB8 }, /* char/nin41/motr.dat */
                { lbl_1_rodata_3DAC, 0x40126484, 0, 0x000A5438 }, /* char/nin41/motf.dat */
                { lbl_1_rodata_3DC0, 0x400A5EC0, 0, 0x0005C6F4 }, /* char/nin41/motp.dat */
                { lbl_1_rodata_3DD4, 0x40010618, 0, 0x0000832C }, /* char/nin41/motc.dat */
                { lbl_1_rodata_3DE8, 0x400C4011, 0, 0x0005EA3C }, /* char/nin41/mote.dat */
                { lbl_1_rodata_3DFC, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin41/moto.dat */
                { lbl_1_rodata_3E10, 0x400B0F10, 0, 0x0005EE14 }, /* char/nin41/motbs.dat */
                { lbl_1_rodata_3E28, 0x400E50F0, 0, 0x0007EC0C }, /* char/nin41/motbt.dat */
                { lbl_1_rodata_3E40, 0x4006141C, 0, 0x0003792C }, /* char/nin41/motrt.dat */
                { lbl_1_rodata_3E58, 0x40024608, 0, 0x00013E28 }, /* char/nin41/motrm.dat */
                { lbl_1_rodata_3E70, 0x400C5024, 0, 0x0006A138 }, /* char/nin41/motfm.dat */
                { lbl_1_rodata_3E88, 0x40008818, 0, 0x000020E4 }, /* char/nin41/motrtoy.dat */
                { lbl_1_rodata_3EA0, 0x40037600, 0, 0x00019A98 }, /* char/nin41/motes.dat */
                { lbl_1_rodata_3EB8, 0x400918E4, 0, 0x00045684 }, /* char/nin41/motem.dat */
                { lbl_1_rodata_3ED0, 0x400295D9, 0, 0x00012568 }, /* char/nin41/motec.dat */
                { lbl_1_rodata_3EE8, 0x40086FE8, 0, 0x0004B62C }, /* char/nin41/motpm.dat */
            },
            { /* Character 42 */
                { lbl_1_rodata_3F00, 0x40020FDC, 0, 0x00017934 }, /* char/nin42/model0.dat */
                { lbl_1_rodata_3F18, 0x4000DFC0, 0, 0x0000A1F4 }, /* char/nin42/model1.dat */
                { lbl_1_rodata_1D5C, 0x40104EE0, 0, 0x0009854C }, /* char/nin12/motb.dat */
                { lbl_1_rodata_1D70, 0x4009AEF8, 0, 0x0005A6AC }, /* char/nin12/motr.dat */
                { lbl_1_rodata_1D84, 0x40119934, 0, 0x0009E218 }, /* char/nin12/motf.dat */
                { lbl_1_rodata_1D98, 0x400A1054, 0, 0x0005F8A4 }, /* char/nin12/motp.dat */
                { lbl_1_rodata_1DAC, 0x400134A4, 0, 0x00009148 }, /* char/nin12/motc.dat */
                { lbl_1_rodata_1DC0, 0x40093E94, 0, 0x00048400 }, /* char/nin12/mote.dat */
                { lbl_1_rodata_1DD4, 0x400336E0, 0, 0x0001FB54 }, /* char/nin12/moto.dat */
                { lbl_1_rodata_1DE8, 0x400A18B4, 0, 0x0005CD34 }, /* char/nin12/motbs.dat */
                { lbl_1_rodata_1E00, 0x400C7D2C, 0, 0x00070F4C }, /* char/nin12/motbt.dat */
                { lbl_1_rodata_1E18, 0x4007BD40, 0, 0x000495C0 }, /* char/nin12/motrt.dat */
                { lbl_1_rodata_1E30, 0x400454C4, 0, 0x00023B4C }, /* char/nin12/motrm.dat */
                { lbl_1_rodata_1E48, 0x400B3964, 0, 0x0006004C }, /* char/nin12/motfm.dat */
                { lbl_1_rodata_1E60, 0x40008818, 0, 0x000020E4 }, /* char/nin12/motrtoy.dat */
                { lbl_1_rodata_1E78, 0x40024D38, 0, 0x0001112C }, /* char/nin12/motes.dat */
                { lbl_1_rodata_1E90, 0x40067F14, 0, 0x00032FC0 }, /* char/nin12/motem.dat */
                { lbl_1_rodata_1EA8, 0x40026204, 0, 0x000113EC }, /* char/nin12/motec.dat */
                { lbl_1_rodata_1EC0, 0x4008892C, 0, 0x000514F0 }, /* char/nin12/motpm.dat */
            },
            { /* Character 43 */
                { lbl_1_rodata_3F30, 0x40022D3C, 0, 0x000191A4 }, /* char/nin43/model0.dat */
                { lbl_1_rodata_3F48, 0x4000FD40, 0, 0x0000B958 }, /* char/nin43/model1.dat */
                { lbl_1_rodata_2ABC, 0x4010D3F0, 0, 0x00096260 }, /* char/nin20/motb.dat */
                { lbl_1_rodata_2AD0, 0x40070C74, 0, 0x00040B74 }, /* char/nin20/motr.dat */
                { lbl_1_rodata_2AE4, 0x4010A880, 0, 0x0008BDC4 }, /* char/nin20/motf.dat */
                { lbl_1_rodata_2AF8, 0x4008BAF0, 0, 0x0004FA1C }, /* char/nin20/motp.dat */
                { lbl_1_rodata_2B0C, 0x4001396C, 0, 0x00009320 }, /* char/nin20/motc.dat */
                { lbl_1_rodata_2B20, 0x4008AF98, 0, 0x000421C4 }, /* char/nin20/mote.dat */
                { lbl_1_rodata_2B34, 0x400336E0, 0, 0x0001FB54 }, /* char/nin20/moto.dat */
                { lbl_1_rodata_2B48, 0x4008CB38, 0, 0x0004AE80 }, /* char/nin20/motbs.dat */
                { lbl_1_rodata_2B60, 0x400E3B50, 0, 0x0007ECDC }, /* char/nin20/motbt.dat */
                { lbl_1_rodata_2B78, 0x4004EE38, 0, 0x0002CF3C }, /* char/nin20/motrt.dat */
                { lbl_1_rodata_2B90, 0x40021FD0, 0, 0x0001206C }, /* char/nin20/motrm.dat */
                { lbl_1_rodata_2BA8, 0x400A16DC, 0, 0x000501F8 }, /* char/nin20/motfm.dat */
                { lbl_1_rodata_2BC0, 0x40008818, 0, 0x000020E4 }, /* char/nin20/motrtoy.dat */
                { lbl_1_rodata_2BD8, 0x4002324C, 0, 0x0000FFB0 }, /* char/nin20/motes.dat */
                { lbl_1_rodata_2BF0, 0x400670B8, 0, 0x00030B0C }, /* char/nin20/motem.dat */
                { lbl_1_rodata_2C08, 0x40020080, 0, 0x0000DC28 }, /* char/nin20/motec.dat */
                { lbl_1_rodata_2C20, 0x40072C38, 0, 0x0004023C }, /* char/nin20/motpm.dat */
            },
            { /* Character 44 */
                { lbl_1_rodata_3F60, 0x40016320, 0, 0x0000E1BC }, /* char/nin44/model0.dat */
                { lbl_1_rodata_3F78, 0x40012C40, 0, 0x0000B6F0 }, /* char/nin44/model1.dat */
                { lbl_1_rodata_240C, 0x400FF80C, 0, 0x0008E938 }, /* char/nin16/motb.dat */
                { lbl_1_rodata_2420, 0x40070840, 0, 0x0003FCE8 }, /* char/nin16/motr.dat */
                { lbl_1_rodata_2434, 0x4010B5D0, 0, 0x00090E6C }, /* char/nin16/motf.dat */
                { lbl_1_rodata_2448, 0x400997A4, 0, 0x00053410 }, /* char/nin16/motp.dat */
                { lbl_1_rodata_245C, 0x400166A4, 0, 0x0000A878 }, /* char/nin16/motc.dat */
                { lbl_1_rodata_2470, 0x4008C894, 0, 0x00044A10 }, /* char/nin16/mote.dat */
                { lbl_1_rodata_2484, 0x400336E0, 0, 0x0001FB54 }, /* char/nin16/moto.dat */
                { lbl_1_rodata_2498, 0x400A2460, 0, 0x00056EEC }, /* char/nin16/motbs.dat */
                { lbl_1_rodata_24B0, 0x400CCDD4, 0, 0x00071018 }, /* char/nin16/motbt.dat */
                { lbl_1_rodata_24C8, 0x4004E51C, 0, 0x0002BC28 }, /* char/nin16/motrt.dat */
                { lbl_1_rodata_24E0, 0x40023648, 0, 0x00012090 }, /* char/nin16/motrm.dat */
                { lbl_1_rodata_24F8, 0x400A5574, 0, 0x000547BC }, /* char/nin16/motfm.dat */
                { lbl_1_rodata_2510, 0x40008818, 0, 0x000020E4 }, /* char/nin16/motrtoy.dat */
                { lbl_1_rodata_2528, 0x40025C04, 0, 0x00011890 }, /* char/nin16/motes.dat */
                { lbl_1_rodata_2540, 0x40060CEC, 0, 0x0002FA5C }, /* char/nin16/motem.dat */
                { lbl_1_rodata_2558, 0x40023608, 0, 0x0000EFA0 }, /* char/nin16/motec.dat */
                { lbl_1_rodata_2570, 0x4007F2C4, 0, 0x00044BE0 }, /* char/nin16/motpm.dat */
            },
            { /* Character 45 */
                { lbl_1_rodata_3F90, 0x40016320, 0, 0x0000E198 }, /* char/nin45/model0.dat */
                { lbl_1_rodata_3FA8, 0x40012C40, 0, 0x0000B6CC }, /* char/nin45/model1.dat */
                { lbl_1_rodata_240C, 0x400FF80C, 0, 0x0008E938 }, /* char/nin16/motb.dat */
                { lbl_1_rodata_2420, 0x40070840, 0, 0x0003FCE8 }, /* char/nin16/motr.dat */
                { lbl_1_rodata_2434, 0x4010B5D0, 0, 0x00090E6C }, /* char/nin16/motf.dat */
                { lbl_1_rodata_2448, 0x400997A4, 0, 0x00053410 }, /* char/nin16/motp.dat */
                { lbl_1_rodata_245C, 0x400166A4, 0, 0x0000A878 }, /* char/nin16/motc.dat */
                { lbl_1_rodata_2470, 0x4008C894, 0, 0x00044A10 }, /* char/nin16/mote.dat */
                { lbl_1_rodata_2484, 0x400336E0, 0, 0x0001FB54 }, /* char/nin16/moto.dat */
                { lbl_1_rodata_2498, 0x400A2460, 0, 0x00056EEC }, /* char/nin16/motbs.dat */
                { lbl_1_rodata_24B0, 0x400CCDD4, 0, 0x00071018 }, /* char/nin16/motbt.dat */
                { lbl_1_rodata_24C8, 0x4004E51C, 0, 0x0002BC28 }, /* char/nin16/motrt.dat */
                { lbl_1_rodata_24E0, 0x40023648, 0, 0x00012090 }, /* char/nin16/motrm.dat */
                { lbl_1_rodata_24F8, 0x400A5574, 0, 0x000547BC }, /* char/nin16/motfm.dat */
                { lbl_1_rodata_2510, 0x40008818, 0, 0x000020E4 }, /* char/nin16/motrtoy.dat */
                { lbl_1_rodata_2528, 0x40025C04, 0, 0x00011890 }, /* char/nin16/motes.dat */
                { lbl_1_rodata_2540, 0x40060CEC, 0, 0x0002FA5C }, /* char/nin16/motem.dat */
                { lbl_1_rodata_2558, 0x40023608, 0, 0x0000EFA0 }, /* char/nin16/motec.dat */
                { lbl_1_rodata_2570, 0x4007F2C4, 0, 0x00044BE0 }, /* char/nin16/motpm.dat */
            },
            { /* Character 46 */
                { lbl_1_rodata_3FC0, 0x40016320, 0, 0x0000E1C4 }, /* char/nin46/model0.dat */
                { lbl_1_rodata_3FD8, 0x40012C40, 0, 0x0000B6F8 }, /* char/nin46/model1.dat */
                { lbl_1_rodata_240C, 0x400FF80C, 0, 0x0008E938 }, /* char/nin16/motb.dat */
                { lbl_1_rodata_2420, 0x40070840, 0, 0x0003FCE8 }, /* char/nin16/motr.dat */
                { lbl_1_rodata_2434, 0x4010B5D0, 0, 0x00090E6C }, /* char/nin16/motf.dat */
                { lbl_1_rodata_2448, 0x400997A4, 0, 0x00053410 }, /* char/nin16/motp.dat */
                { lbl_1_rodata_245C, 0x400166A4, 0, 0x0000A878 }, /* char/nin16/motc.dat */
                { lbl_1_rodata_2470, 0x4008C894, 0, 0x00044A10 }, /* char/nin16/mote.dat */
                { lbl_1_rodata_2484, 0x400336E0, 0, 0x0001FB54 }, /* char/nin16/moto.dat */
                { lbl_1_rodata_2498, 0x400A2460, 0, 0x00056EEC }, /* char/nin16/motbs.dat */
                { lbl_1_rodata_24B0, 0x400CCDD4, 0, 0x00071018 }, /* char/nin16/motbt.dat */
                { lbl_1_rodata_24C8, 0x4004E51C, 0, 0x0002BC28 }, /* char/nin16/motrt.dat */
                { lbl_1_rodata_24E0, 0x40023648, 0, 0x00012090 }, /* char/nin16/motrm.dat */
                { lbl_1_rodata_24F8, 0x400A5574, 0, 0x000547BC }, /* char/nin16/motfm.dat */
                { lbl_1_rodata_2510, 0x40008818, 0, 0x000020E4 }, /* char/nin16/motrtoy.dat */
                { lbl_1_rodata_2528, 0x40025C04, 0, 0x00011890 }, /* char/nin16/motes.dat */
                { lbl_1_rodata_2540, 0x40060CEC, 0, 0x0002FA5C }, /* char/nin16/motem.dat */
                { lbl_1_rodata_2558, 0x40023608, 0, 0x0000EFA0 }, /* char/nin16/motec.dat */
                { lbl_1_rodata_2570, 0x4007F2C4, 0, 0x00044BE0 }, /* char/nin16/motpm.dat */
            },
            { /* Character 47 */
                { lbl_1_rodata_3FF0, 0x40016320, 0, 0x0000E0FC }, /* char/nin47/model0.dat */
                { lbl_1_rodata_4008, 0x40012C40, 0, 0x0000B630 }, /* char/nin47/model1.dat */
                { lbl_1_rodata_240C, 0x400FF80C, 0, 0x0008E938 }, /* char/nin16/motb.dat */
                { lbl_1_rodata_2420, 0x40070840, 0, 0x0003FCE8 }, /* char/nin16/motr.dat */
                { lbl_1_rodata_2434, 0x4010B5D0, 0, 0x00090E6C }, /* char/nin16/motf.dat */
                { lbl_1_rodata_2448, 0x400997A4, 0, 0x00053410 }, /* char/nin16/motp.dat */
                { lbl_1_rodata_245C, 0x400166A4, 0, 0x0000A878 }, /* char/nin16/motc.dat */
                { lbl_1_rodata_2470, 0x4008C894, 0, 0x00044A10 }, /* char/nin16/mote.dat */
                { lbl_1_rodata_2484, 0x400336E0, 0, 0x0001FB54 }, /* char/nin16/moto.dat */
                { lbl_1_rodata_2498, 0x400A2460, 0, 0x00056EEC }, /* char/nin16/motbs.dat */
                { lbl_1_rodata_24B0, 0x400CCDD4, 0, 0x00071018 }, /* char/nin16/motbt.dat */
                { lbl_1_rodata_24C8, 0x4004E51C, 0, 0x0002BC28 }, /* char/nin16/motrt.dat */
                { lbl_1_rodata_24E0, 0x40023648, 0, 0x00012090 }, /* char/nin16/motrm.dat */
                { lbl_1_rodata_24F8, 0x400A5574, 0, 0x000547BC }, /* char/nin16/motfm.dat */
                { lbl_1_rodata_2510, 0x40008818, 0, 0x000020E4 }, /* char/nin16/motrtoy.dat */
                { lbl_1_rodata_2528, 0x40025C04, 0, 0x00011890 }, /* char/nin16/motes.dat */
                { lbl_1_rodata_2540, 0x40060CEC, 0, 0x0002FA5C }, /* char/nin16/motem.dat */
                { lbl_1_rodata_2558, 0x40023608, 0, 0x0000EFA0 }, /* char/nin16/motec.dat */
                { lbl_1_rodata_2570, 0x4007F2C4, 0, 0x00044BE0 }, /* char/nin16/motpm.dat */
            },
            { /* Character 48 */
                { lbl_1_rodata_4020, 0x40012910, 0, 0x0000CF04 }, /* char/nin48/model0.dat */
                { lbl_1_rodata_4038, 0x4000D4C0, 0, 0x000089BC }, /* char/nin48/model1.dat */
                { lbl_1_rodata_4050, 0x40106D94, 0, 0x000924E8 }, /* char/nin48/motb.dat */
                { lbl_1_rodata_4064, 0x40074128, 0, 0x00042BDC }, /* char/nin48/motr.dat */
                { lbl_1_rodata_4078, 0x40114C60, 0, 0x000A0C5C }, /* char/nin48/motf.dat */
                { lbl_1_rodata_408C, 0x4009AB80, 0, 0x000583A8 }, /* char/nin48/motp.dat */
                { lbl_1_rodata_40A0, 0x400168E4, 0, 0x00009DF0 }, /* char/nin48/motc.dat */
                { lbl_1_rodata_40B4, 0x400AE6A9, 0, 0x0005270C }, /* char/nin48/mote.dat */
                { lbl_1_rodata_40C8, 0x4004E820, 0, 0x0002E358 }, /* char/nin48/moto.dat */
                { lbl_1_rodata_40DC, 0x400A7AD0, 0, 0x0005BAD0 }, /* char/nin48/motbs.dat */
                { lbl_1_rodata_40F4, 0x400D7814, 0, 0x00078FA8 }, /* char/nin48/motbt.dat */
                { lbl_1_rodata_410C, 0x400552FC, 0, 0x00031338 }, /* char/nin48/motrt.dat */
                { lbl_1_rodata_4124, 0x40026710, 0, 0x00013EAC }, /* char/nin48/motrm.dat */
                { lbl_1_rodata_413C, 0x400A77B8, 0, 0x0005C8E0 }, /* char/nin48/motfm.dat */
                { lbl_1_rodata_4154, 0x40008818, 0, 0x000020E4 }, /* char/nin48/motrtoy.dat */
                { lbl_1_rodata_416C, 0x4002A408, 0, 0x000141AC }, /* char/nin48/motes.dat */
                { lbl_1_rodata_4184, 0x4007E20C, 0, 0x0003BAA4 }, /* char/nin48/motem.dat */
                { lbl_1_rodata_419C, 0x40028491, 0, 0x0001175C }, /* char/nin48/motec.dat */
                { lbl_1_rodata_41B4, 0x4007DF38, 0, 0x00047EFC }, /* char/nin48/motpm.dat */
            },
            { /* Character 49 */
                { lbl_1_rodata_41CC, 0x40012910, 0, 0x0000CEDC }, /* char/nin49/model0.dat */
                { lbl_1_rodata_41E4, 0x4000D4C0, 0, 0x00008994 }, /* char/nin49/model1.dat */
                { lbl_1_rodata_4050, 0x40106D94, 0, 0x000924E8 }, /* char/nin48/motb.dat */
                { lbl_1_rodata_4064, 0x40074128, 0, 0x00042BDC }, /* char/nin48/motr.dat */
                { lbl_1_rodata_4078, 0x40114C60, 0, 0x000A0C5C }, /* char/nin48/motf.dat */
                { lbl_1_rodata_408C, 0x4009AB80, 0, 0x000583A8 }, /* char/nin48/motp.dat */
                { lbl_1_rodata_40A0, 0x400168E4, 0, 0x00009DF0 }, /* char/nin48/motc.dat */
                { lbl_1_rodata_40B4, 0x400AE6A9, 0, 0x0005270C }, /* char/nin48/mote.dat */
                { lbl_1_rodata_40C8, 0x4004E820, 0, 0x0002E358 }, /* char/nin48/moto.dat */
                { lbl_1_rodata_40DC, 0x400A7AD0, 0, 0x0005BAD0 }, /* char/nin48/motbs.dat */
                { lbl_1_rodata_40F4, 0x400D7814, 0, 0x00078FA8 }, /* char/nin48/motbt.dat */
                { lbl_1_rodata_410C, 0x400552FC, 0, 0x00031338 }, /* char/nin48/motrt.dat */
                { lbl_1_rodata_4124, 0x40026710, 0, 0x00013EAC }, /* char/nin48/motrm.dat */
                { lbl_1_rodata_413C, 0x400A77B8, 0, 0x0005C8E0 }, /* char/nin48/motfm.dat */
                { lbl_1_rodata_4154, 0x40008818, 0, 0x000020E4 }, /* char/nin48/motrtoy.dat */
                { lbl_1_rodata_416C, 0x4002A408, 0, 0x000141AC }, /* char/nin48/motes.dat */
                { lbl_1_rodata_4184, 0x4007E20C, 0, 0x0003BAA4 }, /* char/nin48/motem.dat */
                { lbl_1_rodata_419C, 0x40028491, 0, 0x0001175C }, /* char/nin48/motec.dat */
                { lbl_1_rodata_41B4, 0x4007DF38, 0, 0x00047EFC }, /* char/nin48/motpm.dat */
            },
            { /* Character 50 */
                { lbl_1_rodata_41FC, 0x40013AD4, 0, 0x0000DDC8 }, /* char/nin50/model0.dat */
                { lbl_1_rodata_4214, 0x4000D7E0, 0, 0x00008C38 }, /* char/nin50/model1.dat */
                { lbl_1_rodata_4050, 0x40106D94, 0, 0x000924E8 }, /* char/nin48/motb.dat */
                { lbl_1_rodata_4064, 0x40074128, 0, 0x00042BDC }, /* char/nin48/motr.dat */
                { lbl_1_rodata_4078, 0x40114C60, 0, 0x000A0C5C }, /* char/nin48/motf.dat */
                { lbl_1_rodata_408C, 0x4009AB80, 0, 0x000583A8 }, /* char/nin48/motp.dat */
                { lbl_1_rodata_40A0, 0x400168E4, 0, 0x00009DF0 }, /* char/nin48/motc.dat */
                { lbl_1_rodata_40B4, 0x400AE6A9, 0, 0x0005270C }, /* char/nin48/mote.dat */
                { lbl_1_rodata_40C8, 0x4004E820, 0, 0x0002E358 }, /* char/nin48/moto.dat */
                { lbl_1_rodata_40DC, 0x400A7AD0, 0, 0x0005BAD0 }, /* char/nin48/motbs.dat */
                { lbl_1_rodata_40F4, 0x400D7814, 0, 0x00078FA8 }, /* char/nin48/motbt.dat */
                { lbl_1_rodata_410C, 0x400552FC, 0, 0x00031338 }, /* char/nin48/motrt.dat */
                { lbl_1_rodata_4124, 0x40026710, 0, 0x00013EAC }, /* char/nin48/motrm.dat */
                { lbl_1_rodata_413C, 0x400A77B8, 0, 0x0005C8E0 }, /* char/nin48/motfm.dat */
                { lbl_1_rodata_4154, 0x40008818, 0, 0x000020E4 }, /* char/nin48/motrtoy.dat */
                { lbl_1_rodata_416C, 0x4002A408, 0, 0x000141AC }, /* char/nin48/motes.dat */
                { lbl_1_rodata_4184, 0x4007E20C, 0, 0x0003BAA4 }, /* char/nin48/motem.dat */
                { lbl_1_rodata_419C, 0x40028491, 0, 0x0001175C }, /* char/nin48/motec.dat */
                { lbl_1_rodata_41B4, 0x4007DF38, 0, 0x00047EFC }, /* char/nin48/motpm.dat */
            },
            { /* Character 51 */
                { lbl_1_rodata_422C, 0x40012910, 0, 0x0000CEB0 }, /* char/nin51/model0.dat */
                { lbl_1_rodata_4244, 0x4000D4C0, 0, 0x00008968 }, /* char/nin51/model1.dat */
                { lbl_1_rodata_4050, 0x40106D94, 0, 0x000924E8 }, /* char/nin48/motb.dat */
                { lbl_1_rodata_4064, 0x40074128, 0, 0x00042BDC }, /* char/nin48/motr.dat */
                { lbl_1_rodata_4078, 0x40114C60, 0, 0x000A0C5C }, /* char/nin48/motf.dat */
                { lbl_1_rodata_408C, 0x4009AB80, 0, 0x000583A8 }, /* char/nin48/motp.dat */
                { lbl_1_rodata_40A0, 0x400168E4, 0, 0x00009DF0 }, /* char/nin48/motc.dat */
                { lbl_1_rodata_40B4, 0x400AE6A9, 0, 0x0005270C }, /* char/nin48/mote.dat */
                { lbl_1_rodata_40C8, 0x4004E820, 0, 0x0002E358 }, /* char/nin48/moto.dat */
                { lbl_1_rodata_40DC, 0x400A7AD0, 0, 0x0005BAD0 }, /* char/nin48/motbs.dat */
                { lbl_1_rodata_40F4, 0x400D7814, 0, 0x00078FA8 }, /* char/nin48/motbt.dat */
                { lbl_1_rodata_410C, 0x400552FC, 0, 0x00031338 }, /* char/nin48/motrt.dat */
                { lbl_1_rodata_4124, 0x40026710, 0, 0x00013EAC }, /* char/nin48/motrm.dat */
                { lbl_1_rodata_413C, 0x400A77B8, 0, 0x0005C8E0 }, /* char/nin48/motfm.dat */
                { lbl_1_rodata_4154, 0x40008818, 0, 0x000020E4 }, /* char/nin48/motrtoy.dat */
                { lbl_1_rodata_416C, 0x4002A408, 0, 0x000141AC }, /* char/nin48/motes.dat */
                { lbl_1_rodata_4184, 0x4007E20C, 0, 0x0003BAA4 }, /* char/nin48/motem.dat */
                { lbl_1_rodata_419C, 0x40028491, 0, 0x0001175C }, /* char/nin48/motec.dat */
                { lbl_1_rodata_41B4, 0x4007DF38, 0, 0x00047EFC }, /* char/nin48/motpm.dat */
            },
            { /* Character 52 */
                { lbl_1_rodata_425C, 0x4001AE1C, 0, 0x0001157C }, /* char/nin52/model0.dat */
                { lbl_1_rodata_4274, 0x4000FFE0, 0, 0x00009BD8 }, /* char/nin52/model1.dat */
                { lbl_1_rodata_3080, 0x400D9004, 0, 0x0007DC34 }, /* char/nin27/motb.dat */
                { lbl_1_rodata_3094, 0x4005828C, 0, 0x000318E8 }, /* char/nin27/motr.dat */
                { lbl_1_rodata_30A8, 0x400E77C8, 0, 0x00084D44 }, /* char/nin27/motf.dat */
                { lbl_1_rodata_30BC, 0x40071294, 0, 0x0003E188 }, /* char/nin27/motp.dat */
                { lbl_1_rodata_30D0, 0x40011370, 0, 0x00008FA8 }, /* char/nin27/motc.dat */
                { lbl_1_rodata_30E4, 0x40077E54, 0, 0x0003C340 }, /* char/nin27/mote.dat */
                { lbl_1_rodata_30F8, 0x400336E0, 0, 0x0001FB54 }, /* char/nin27/moto.dat */
                { lbl_1_rodata_310C, 0x40089DEC, 0, 0x0004C700 }, /* char/nin27/motbs.dat */
                { lbl_1_rodata_3124, 0x400B74D8, 0, 0x00069C9C }, /* char/nin27/motbt.dat */
                { lbl_1_rodata_313C, 0x4003EDC8, 0, 0x00021E78 }, /* char/nin27/motrt.dat */
                { lbl_1_rodata_3154, 0x4001D924, 0, 0x0000E02C }, /* char/nin27/motrm.dat */
                { lbl_1_rodata_316C, 0x40084518, 0, 0x0004750C }, /* char/nin27/motfm.dat */
                { lbl_1_rodata_3184, 0x40008818, 0, 0x000020E4 }, /* char/nin27/motrtoy.dat */
                { lbl_1_rodata_319C, 0x40020AD0, 0, 0x0000F47C }, /* char/nin27/motes.dat */
                { lbl_1_rodata_31B4, 0x4005013C, 0, 0x000274E4 }, /* char/nin27/motem.dat */
                { lbl_1_rodata_31CC, 0x40021F9C, 0, 0x0000FB58 }, /* char/nin27/motec.dat */
                { lbl_1_rodata_31E4, 0x4005E514, 0, 0x00033954 }, /* char/nin27/motpm.dat */
            },
            { /* Character 53 */
                { lbl_1_rodata_428C, 0x4001A71C, 0, 0x000112D0 }, /* char/nin53/model0.dat */
                { lbl_1_rodata_42A4, 0x4000F8E0, 0, 0x00009924 }, /* char/nin53/model1.dat */
                { lbl_1_rodata_3080, 0x400D9004, 0, 0x0007DC34 }, /* char/nin27/motb.dat */
                { lbl_1_rodata_3094, 0x4005828C, 0, 0x000318E8 }, /* char/nin27/motr.dat */
                { lbl_1_rodata_30A8, 0x400E77C8, 0, 0x00084D44 }, /* char/nin27/motf.dat */
                { lbl_1_rodata_30BC, 0x40071294, 0, 0x0003E188 }, /* char/nin27/motp.dat */
                { lbl_1_rodata_30D0, 0x40011370, 0, 0x00008FA8 }, /* char/nin27/motc.dat */
                { lbl_1_rodata_30E4, 0x40077E54, 0, 0x0003C340 }, /* char/nin27/mote.dat */
                { lbl_1_rodata_30F8, 0x400336E0, 0, 0x0001FB54 }, /* char/nin27/moto.dat */
                { lbl_1_rodata_310C, 0x40089DEC, 0, 0x0004C700 }, /* char/nin27/motbs.dat */
                { lbl_1_rodata_3124, 0x400B74D8, 0, 0x00069C9C }, /* char/nin27/motbt.dat */
                { lbl_1_rodata_313C, 0x4003EDC8, 0, 0x00021E78 }, /* char/nin27/motrt.dat */
                { lbl_1_rodata_3154, 0x4001D924, 0, 0x0000E02C }, /* char/nin27/motrm.dat */
                { lbl_1_rodata_316C, 0x40084518, 0, 0x0004750C }, /* char/nin27/motfm.dat */
                { lbl_1_rodata_3184, 0x40008818, 0, 0x000020E4 }, /* char/nin27/motrtoy.dat */
                { lbl_1_rodata_319C, 0x40020AD0, 0, 0x0000F47C }, /* char/nin27/motes.dat */
                { lbl_1_rodata_31B4, 0x4005013C, 0, 0x000274E4 }, /* char/nin27/motem.dat */
                { lbl_1_rodata_31CC, 0x40021F9C, 0, 0x0000FB58 }, /* char/nin27/motec.dat */
                { lbl_1_rodata_31E4, 0x4005E514, 0, 0x00033954 }, /* char/nin27/motpm.dat */
            },
        },
        { /* Bank 1 */
            { /* Character 0 */
                { lbl_1_rodata_91C, 0x4001E0CC, 0, 0x00012DE4 }, /* char/nin00/model0.dat */
                { lbl_1_rodata_934, 0x4000D740, 0, 0x00009230 }, /* char/nin00/model1.dat */
                { lbl_1_rodata_42BC, 0x4006B68A, 0, 0x000482D0 }, /* char/nin00/motb2.dat */
                { lbl_1_rodata_42D4, 0x4003530A, 0, 0x00022FBC }, /* char/nin00/motr2.dat */
                { lbl_1_rodata_42EC, 0x4006C460, 0, 0x000461C4 }, /* char/nin00/motf2.dat */
                { lbl_1_rodata_4304, 0x400463F6, 0, 0x0002F958 }, /* char/nin00/motp2.dat */
                { lbl_1_rodata_431C, 0x40004F52, 0, 0x000032A0 }, /* char/nin00/motc2.dat */
                { lbl_1_rodata_4334, 0x4004134C, 0, 0x0002B6C4 }, /* char/nin00/mote2.dat */
                { lbl_1_rodata_9C4, 0x40060268, 0, 0x00039908 }, /* char/nin00/moto.dat */
                { lbl_1_rodata_434C, 0x4003EF10, 0, 0x00028C6C }, /* char/nin00/motbs2.dat */
                { lbl_1_rodata_4364, 0x40053C78, 0, 0x000379C4 }, /* char/nin00/motbt2.dat */
                { lbl_1_rodata_437C, 0x4002151A, 0, 0x00014F54 }, /* char/nin00/motrt2.dat */
                { lbl_1_rodata_4394, 0x4000E51E, 0, 0x00008184 }, /* char/nin00/motrm2.dat */
                { lbl_1_rodata_43AC, 0x4003FA2A, 0, 0x00026DB4 }, /* char/nin00/motfm2.dat */
                { lbl_1_rodata_43C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin00/motrtoy2.dat */
                { lbl_1_rodata_43DC, 0x4000EFCE, 0, 0x00008CDC }, /* char/nin00/motes2.dat */
                { lbl_1_rodata_43F4, 0x4002A1AE, 0, 0x0001BA08 }, /* char/nin00/motem2.dat */
                { lbl_1_rodata_440C, 0x40014CC8, 0, 0x0000D1DC }, /* char/nin00/motec2.dat */
                { lbl_1_rodata_4424, 0x40039BD8, 0, 0x00026FD4 }, /* char/nin00/motpm2.dat */
            },
            { /* Character 1 */
                { lbl_1_rodata_AC8, 0x40025734, 0, 0x0001803C }, /* char/nin01/model0.dat */
                { lbl_1_rodata_AE0, 0x40010340, 0, 0x0000B790 }, /* char/nin01/model1.dat */
                { lbl_1_rodata_443C, 0x40071B74, 0, 0x0004CBE0 }, /* char/nin01/motb2.dat */
                { lbl_1_rodata_4454, 0x400330EA, 0, 0x00021CB8 }, /* char/nin01/motr2.dat */
                { lbl_1_rodata_446C, 0x4006E90E, 0, 0x0004798C }, /* char/nin01/motf2.dat */
                { lbl_1_rodata_4484, 0x4003E156, 0, 0x0002A490 }, /* char/nin01/motp2.dat */
                { lbl_1_rodata_449C, 0x400051F6, 0, 0x0000356C }, /* char/nin01/motc2.dat */
                { lbl_1_rodata_44B4, 0x400381B0, 0, 0x00025678 }, /* char/nin01/mote2.dat */
                { lbl_1_rodata_B70, 0x400336E0, 0, 0x0001FB54 }, /* char/nin01/moto.dat */
                { lbl_1_rodata_44CC, 0x40042B48, 0, 0x0002B5FC }, /* char/nin01/motbs2.dat */
                { lbl_1_rodata_44E4, 0x40057066, 0, 0x0003A394 }, /* char/nin01/motbt2.dat */
                { lbl_1_rodata_44FC, 0x40020BB4, 0, 0x000150B8 }, /* char/nin01/motrt2.dat */
                { lbl_1_rodata_4514, 0x40010964, 0, 0x00009CE8 }, /* char/nin01/motrm2.dat */
                { lbl_1_rodata_452C, 0x4003F8D8, 0, 0x0002706C }, /* char/nin01/motfm2.dat */
                { lbl_1_rodata_4544, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin01/motrtoy2.dat */
                { lbl_1_rodata_455C, 0x4000E896, 0, 0x00008ADC }, /* char/nin01/motes2.dat */
                { lbl_1_rodata_4574, 0x40029E6C, 0, 0x0001B9A4 }, /* char/nin01/motem2.dat */
                { lbl_1_rodata_458C, 0x4000FB9C, 0, 0x00009A00 }, /* char/nin01/motec2.dat */
                { lbl_1_rodata_45A4, 0x40036258, 0, 0x00024C3C }, /* char/nin01/motpm2.dat */
            },
            { /* Character 2 */
                { lbl_1_rodata_C74, 0x4001D3B8, 0, 0x00015034 }, /* char/nin02/model0.dat */
                { lbl_1_rodata_C8C, 0x4000EDE0, 0, 0x0000AD10 }, /* char/nin02/model1.dat */
                { lbl_1_rodata_45BC, 0x4004F750, 0, 0x000330FC }, /* char/nin02/motb2.dat */
                { lbl_1_rodata_45D4, 0x40026116, 0, 0x000176E8 }, /* char/nin02/motr2.dat */
                { lbl_1_rodata_45EC, 0x400512CA, 0, 0x000314FC }, /* char/nin02/motf2.dat */
                { lbl_1_rodata_4604, 0x40030326, 0, 0x0001F2F4 }, /* char/nin02/motp2.dat */
                { lbl_1_rodata_461C, 0x40003DFA, 0, 0x0000259C }, /* char/nin02/motc2.dat */
                { lbl_1_rodata_4634, 0x4002AE18, 0, 0x0001B4AC }, /* char/nin02/mote2.dat */
                { lbl_1_rodata_D1C, 0x40033688, 0, 0x0001FBB8 }, /* char/nin02/moto.dat */
                { lbl_1_rodata_464C, 0x4002D4E4, 0, 0x0001BC0C }, /* char/nin02/motbs2.dat */
                { lbl_1_rodata_4664, 0x40041982, 0, 0x00029C54 }, /* char/nin02/motbt2.dat */
                { lbl_1_rodata_467C, 0x40019D7C, 0, 0x0000EFDC }, /* char/nin02/motrt2.dat */
                { lbl_1_rodata_4694, 0x4000C01A, 0, 0x0000626C }, /* char/nin02/motrm2.dat */
                { lbl_1_rodata_46AC, 0x4002D21A, 0, 0x00019420 }, /* char/nin02/motfm2.dat */
                { lbl_1_rodata_46C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin02/motrtoy2.dat */
                { lbl_1_rodata_46DC, 0x4000A1B0, 0, 0x00005930 }, /* char/nin02/motes2.dat */
                { lbl_1_rodata_46F4, 0x40015A48, 0, 0x0000CFC0 }, /* char/nin02/motem2.dat */
                { lbl_1_rodata_470C, 0x4001545A, 0, 0x0000DCEC }, /* char/nin02/motec2.dat */
                { lbl_1_rodata_4724, 0x40024B20, 0, 0x00017880 }, /* char/nin02/motpm2.dat */
            },
            { /* Character 3 */
                { lbl_1_rodata_E20, 0x40021A44, 0, 0x00015E08 }, /* char/nin03/model0.dat */
                { lbl_1_rodata_E38, 0x40013E80, 0, 0x0000C09C }, /* char/nin03/model1.dat */
                { lbl_1_rodata_473C, 0x4005B674, 0, 0x0003B850 }, /* char/nin03/motb2.dat */
                { lbl_1_rodata_4754, 0x4002A888, 0, 0x0001AD54 }, /* char/nin03/motr2.dat */
                { lbl_1_rodata_476C, 0x40066E30, 0, 0x0003FDB0 }, /* char/nin03/motf2.dat */
                { lbl_1_rodata_4784, 0x40034D20, 0, 0x000229F8 }, /* char/nin03/motp2.dat */
                { lbl_1_rodata_479C, 0x40004FA6, 0, 0x0000325C }, /* char/nin03/motc2.dat */
                { lbl_1_rodata_47B4, 0x4002A838, 0, 0x0001AF58 }, /* char/nin03/mote2.dat */
                { lbl_1_rodata_EC8, 0x400336E0, 0, 0x0001FB54 }, /* char/nin03/moto.dat */
                { lbl_1_rodata_47CC, 0x400326BC, 0, 0x0001ED5C }, /* char/nin03/motbs2.dat */
                { lbl_1_rodata_47E4, 0x40049FB6, 0, 0x0002F7F4 }, /* char/nin03/motbt2.dat */
                { lbl_1_rodata_47FC, 0x4001DBE2, 0, 0x00011EB0 }, /* char/nin03/motrt2.dat */
                { lbl_1_rodata_4814, 0x4000D434, 0, 0x00007404 }, /* char/nin03/motrm2.dat */
                { lbl_1_rodata_482C, 0x40037CB2, 0, 0x00020D5C }, /* char/nin03/motfm2.dat */
                { lbl_1_rodata_4844, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin03/motrtoy2.dat */
                { lbl_1_rodata_485C, 0x4000D3E4, 0, 0x00007AC8 }, /* char/nin03/motes2.dat */
                { lbl_1_rodata_4874, 0x400241E0, 0, 0x00017754 }, /* char/nin03/motem2.dat */
                { lbl_1_rodata_488C, 0x400074FA, 0, 0x00003B58 }, /* char/nin03/motec2.dat */
                { lbl_1_rodata_48A4, 0x400296F0, 0, 0x0001B180 }, /* char/nin03/motpm2.dat */
            },
            { /* Character 4 */
                { lbl_1_rodata_FCC, 0x4001DA50, 0, 0x00014788 }, /* char/nin04/model0.dat */
                { lbl_1_rodata_FE4, 0x40012940, 0, 0x0000C298 }, /* char/nin04/model1.dat */
                { lbl_1_rodata_48BC, 0x4006A3E0, 0, 0x000433F4 }, /* char/nin04/motb2.dat */
                { lbl_1_rodata_48D4, 0x40027CE6, 0, 0x00019288 }, /* char/nin04/motr2.dat */
                { lbl_1_rodata_48EC, 0x4004CB76, 0, 0x0002E608 }, /* char/nin04/motf2.dat */
                { lbl_1_rodata_4904, 0x4002CE6E, 0, 0x0001CD24 }, /* char/nin04/motp2.dat */
                { lbl_1_rodata_491C, 0x400036F6, 0, 0x000021D4 }, /* char/nin04/motc2.dat */
                { lbl_1_rodata_4934, 0x4003C714, 0, 0x00026594 }, /* char/nin04/mote2.dat */
                { lbl_1_rodata_1074, 0x40041E74, 0, 0x00028DE4 }, /* char/nin04/moto.dat */
                { lbl_1_rodata_494C, 0x400419F0, 0, 0x00027E8C }, /* char/nin04/motbs2.dat */
                { lbl_1_rodata_4964, 0x4005062C, 0, 0x00032064 }, /* char/nin04/motbt2.dat */
                { lbl_1_rodata_497C, 0x4001A68E, 0, 0x00010100 }, /* char/nin04/motrt2.dat */
                { lbl_1_rodata_4994, 0x4000BD0C, 0, 0x00006490 }, /* char/nin04/motrm2.dat */
                { lbl_1_rodata_49AC, 0x4002BA3A, 0, 0x00018890 }, /* char/nin04/motfm2.dat */
                { lbl_1_rodata_49C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin04/motrtoy2.dat */
                { lbl_1_rodata_49DC, 0x4000C5B2, 0, 0x00006B28 }, /* char/nin04/motes2.dat */
                { lbl_1_rodata_49F4, 0x40020164, 0, 0x000136F8 }, /* char/nin04/motem2.dat */
                { lbl_1_rodata_4A0C, 0x4001CBB4, 0, 0x00012298 }, /* char/nin04/motec2.dat */
                { lbl_1_rodata_4A24, 0x400226E4, 0, 0x00015C94 }, /* char/nin04/motpm2.dat */
            },
            { /* Character 5 */
                { lbl_1_rodata_1178, 0x40022118, 0, 0x000187C0 }, /* char/nin05/model0.dat */
                { lbl_1_rodata_1190, 0x400123C0, 0, 0x0000BFF0 }, /* char/nin05/model1.dat */
                { lbl_1_rodata_4A3C, 0x40050AD6, 0, 0x00033BC0 }, /* char/nin05/motb2.dat */
                { lbl_1_rodata_4A54, 0x4002B29A, 0, 0x0001B754 }, /* char/nin05/motr2.dat */
                { lbl_1_rodata_4A6C, 0x4004A654, 0, 0x0002D3CC }, /* char/nin05/motf2.dat */
                { lbl_1_rodata_4A84, 0x4002BEC8, 0, 0x0001C92C }, /* char/nin05/motp2.dat */
                { lbl_1_rodata_4A9C, 0x40003118, 0, 0x00001D60 }, /* char/nin05/motc2.dat */
                { lbl_1_rodata_4AB4, 0x400247BA, 0, 0x0001667C }, /* char/nin05/mote2.dat */
                { lbl_1_rodata_1220, 0x400336E0, 0, 0x0001FB54 }, /* char/nin05/moto.dat */
                { lbl_1_rodata_4ACC, 0x4003179A, 0, 0x0001E794 }, /* char/nin05/motbs2.dat */
                { lbl_1_rodata_4AE4, 0x4003E9CA, 0, 0x000277FC }, /* char/nin05/motbt2.dat */
                { lbl_1_rodata_4AFC, 0x4001C9AC, 0, 0x0001160C }, /* char/nin05/motrt2.dat */
                { lbl_1_rodata_4B14, 0x4000C6AE, 0, 0x00006854 }, /* char/nin05/motrm2.dat */
                { lbl_1_rodata_4B2C, 0x4002C2A0, 0, 0x00018E60 }, /* char/nin05/motfm2.dat */
                { lbl_1_rodata_4B44, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin05/motrtoy2.dat */
                { lbl_1_rodata_4B5C, 0x4000AEE6, 0, 0x00006214 }, /* char/nin05/motes2.dat */
                { lbl_1_rodata_4B74, 0x40018F00, 0, 0x0000F6DC }, /* char/nin05/motem2.dat */
                { lbl_1_rodata_4B8C, 0x4000BBFC, 0, 0x00005C28 }, /* char/nin05/motec2.dat */
                { lbl_1_rodata_4BA4, 0x40022828, 0, 0x000160CC }, /* char/nin05/motpm2.dat */
            },
            { /* Character 6 */
                { lbl_1_rodata_1324, 0x40018A20, 0, 0x00012304 }, /* char/nin06/model0.dat */
                { lbl_1_rodata_133C, 0x4000F780, 0, 0x0000AB70 }, /* char/nin06/model1.dat */
                { lbl_1_rodata_4BBC, 0x4005A288, 0, 0x00039AEC }, /* char/nin06/motb2.dat */
                { lbl_1_rodata_4BD4, 0x400243C0, 0, 0x00015F24 }, /* char/nin06/motr2.dat */
                { lbl_1_rodata_4BEC, 0x400646EE, 0, 0x0003CCEC }, /* char/nin06/motf2.dat */
                { lbl_1_rodata_4C04, 0x400367C6, 0, 0x00023434 }, /* char/nin06/motp2.dat */
                { lbl_1_rodata_4C1C, 0x40004876, 0, 0x000029F8 }, /* char/nin06/motc2.dat */
                { lbl_1_rodata_4C34, 0x40034CBA, 0, 0x00021AD0 }, /* char/nin06/mote2.dat */
                { lbl_1_rodata_13CC, 0x40047D12, 0, 0x0002EC54 }, /* char/nin06/moto.dat */
                { lbl_1_rodata_4C4C, 0x400365E6, 0, 0x000212F8 }, /* char/nin06/motbs2.dat */
                { lbl_1_rodata_4C64, 0x4004AC40, 0, 0x0002F514 }, /* char/nin06/motbt2.dat */
                { lbl_1_rodata_4C7C, 0x400194C0, 0, 0x0000EB48 }, /* char/nin06/motrt2.dat */
                { lbl_1_rodata_4C94, 0x4000B016, 0, 0x00005714 }, /* char/nin06/motrm2.dat */
                { lbl_1_rodata_4CAC, 0x40034024, 0, 0x0001DD38 }, /* char/nin06/motfm2.dat */
                { lbl_1_rodata_4CC4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin06/motrtoy2.dat */
                { lbl_1_rodata_4CDC, 0x4000BDA2, 0, 0x00006620 }, /* char/nin06/motes2.dat */
                { lbl_1_rodata_4CF4, 0x4001AD8C, 0, 0x0000FC34 }, /* char/nin06/motem2.dat */
                { lbl_1_rodata_4D0C, 0x4001A11C, 0, 0x00010ADC }, /* char/nin06/motec2.dat */
                { lbl_1_rodata_4D24, 0x40029CE2, 0, 0x0001B300 }, /* char/nin06/motpm2.dat */
            },
            { /* Character 7 */
                { lbl_1_rodata_14D0, 0x4001C328, 0, 0x0001365C }, /* char/nin07/model0.dat */
                { lbl_1_rodata_14E8, 0x4000EAE0, 0, 0x00008F28 }, /* char/nin07/model1.dat */
                { lbl_1_rodata_4D3C, 0x4005B686, 0, 0x0003AB30 }, /* char/nin07/motb2.dat */
                { lbl_1_rodata_4D54, 0x40024D32, 0, 0x00017034 }, /* char/nin07/motr2.dat */
                { lbl_1_rodata_4D6C, 0x40052E02, 0, 0x00032730 }, /* char/nin07/motf2.dat */
                { lbl_1_rodata_4D84, 0x400300AE, 0, 0x0001E3C8 }, /* char/nin07/motp2.dat */
                { lbl_1_rodata_4D9C, 0x40003006, 0, 0x00001AD4 }, /* char/nin07/motc2.dat */
                { lbl_1_rodata_4DB4, 0x400238FE, 0, 0x00014504 }, /* char/nin07/mote2.dat */
                { lbl_1_rodata_1578, 0x400336E0, 0, 0x0001FB54 }, /* char/nin07/moto.dat */
                { lbl_1_rodata_4DCC, 0x400368F4, 0, 0x00021C08 }, /* char/nin07/motbs2.dat */
                { lbl_1_rodata_4DE4, 0x40048258, 0, 0x0002D55C }, /* char/nin07/motbt2.dat */
                { lbl_1_rodata_4DFC, 0x4001A49A, 0, 0x00010014 }, /* char/nin07/motrt2.dat */
                { lbl_1_rodata_4E14, 0x4000B5B2, 0, 0x00005FE4 }, /* char/nin07/motrm2.dat */
                { lbl_1_rodata_4E2C, 0x4002E658, 0, 0x0001A45C }, /* char/nin07/motfm2.dat */
                { lbl_1_rodata_4E44, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin07/motrtoy2.dat */
                { lbl_1_rodata_4E5C, 0x4000B8F8, 0, 0x00006478 }, /* char/nin07/motes2.dat */
                { lbl_1_rodata_4E74, 0x40019758, 0, 0x0000ECA0 }, /* char/nin07/motem2.dat */
                { lbl_1_rodata_4E8C, 0x4000A088, 0, 0x00004AC4 }, /* char/nin07/motec2.dat */
                { lbl_1_rodata_4EA4, 0x40025B00, 0, 0x00017934 }, /* char/nin07/motpm2.dat */
            },
            { /* Character 8 */
                { lbl_1_rodata_167C, 0x4001D77C, 0, 0x00014104 }, /* char/nin08/model0.dat */
                { lbl_1_rodata_1694, 0x400103C0, 0, 0x00009A1C }, /* char/nin08/model1.dat */
                { lbl_1_rodata_4EBC, 0x4005EEA8, 0, 0x0003D418 }, /* char/nin08/motb2.dat */
                { lbl_1_rodata_4ED4, 0x40025B5E, 0, 0x00017480 }, /* char/nin08/motr2.dat */
                { lbl_1_rodata_4EEC, 0x40051204, 0, 0x000316C0 }, /* char/nin08/motf2.dat */
                { lbl_1_rodata_4F04, 0x4002F91C, 0, 0x0001E5D4 }, /* char/nin08/motp2.dat */
                { lbl_1_rodata_4F1C, 0x40003006, 0, 0x00001AD4 }, /* char/nin08/motc2.dat */
                { lbl_1_rodata_4F34, 0x40020EC0, 0, 0x00013524 }, /* char/nin08/mote2.dat */
                { lbl_1_rodata_1724, 0x400336E0, 0, 0x0001FB54 }, /* char/nin08/moto.dat */
                { lbl_1_rodata_4F4C, 0x40039F6C, 0, 0x000246BC }, /* char/nin08/motbs2.dat */
                { lbl_1_rodata_4F64, 0x4004CB3A, 0, 0x00030AF0 }, /* char/nin08/motbt2.dat */
                { lbl_1_rodata_4F7C, 0x400190BA, 0, 0x0000F270 }, /* char/nin08/motrt2.dat */
                { lbl_1_rodata_4F94, 0x4000AB5A, 0, 0x00005938 }, /* char/nin08/motrm2.dat */
                { lbl_1_rodata_4FAC, 0x4002CB32, 0, 0x00019510 }, /* char/nin08/motfm2.dat */
                { lbl_1_rodata_4FC4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin08/motrtoy2.dat */
                { lbl_1_rodata_4FDC, 0x400072FA, 0, 0x00003440 }, /* char/nin08/motes2.dat */
                { lbl_1_rodata_4FF4, 0x40016576, 0, 0x0000D6B0 }, /* char/nin08/motem2.dat */
                { lbl_1_rodata_500C, 0x4000B434, 0, 0x000056CC }, /* char/nin08/motec2.dat */
                { lbl_1_rodata_5024, 0x400239BA, 0, 0x000169B0 }, /* char/nin08/motpm2.dat */
            },
            { /* Character 9 */
                { lbl_1_rodata_1828, 0x40018B54, 0, 0x00012A70 }, /* char/nin09/model0.dat */
                { lbl_1_rodata_1840, 0x4000D540, 0, 0x00009CC0 }, /* char/nin09/model1.dat */
                { lbl_1_rodata_503C, 0x4004D7E4, 0, 0x00031D7C }, /* char/nin09/motb2.dat */
                { lbl_1_rodata_5054, 0x40037FC6, 0, 0x00022C80 }, /* char/nin09/motr2.dat */
                { lbl_1_rodata_506C, 0x4005EBEE, 0, 0x000387F4 }, /* char/nin09/motf2.dat */
                { lbl_1_rodata_5084, 0x4002CF56, 0, 0x0001D058 }, /* char/nin09/motp2.dat */
                { lbl_1_rodata_509C, 0x40002F1A, 0, 0x000018FC }, /* char/nin09/motc2.dat */
                { lbl_1_rodata_50B4, 0x40028434, 0, 0x00018E74 }, /* char/nin09/mote2.dat */
                { lbl_1_rodata_18D0, 0x400336E0, 0, 0x0001FB54 }, /* char/nin09/moto.dat */
                { lbl_1_rodata_50CC, 0x4002E0C0, 0, 0x0001C780 }, /* char/nin09/motbs2.dat */
                { lbl_1_rodata_50E4, 0x4003E236, 0, 0x000273D0 }, /* char/nin09/motbt2.dat */
                { lbl_1_rodata_50FC, 0x4002CCB6, 0, 0x0001B1AC }, /* char/nin09/motrt2.dat */
                { lbl_1_rodata_5114, 0x4000FE7E, 0, 0x00009080 }, /* char/nin09/motrm2.dat */
                { lbl_1_rodata_512C, 0x40033542, 0, 0x0001CBAC }, /* char/nin09/motfm2.dat */
                { lbl_1_rodata_5144, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin09/motrtoy2.dat */
                { lbl_1_rodata_515C, 0x4000AC66, 0, 0x00005A5C }, /* char/nin09/motes2.dat */
                { lbl_1_rodata_5174, 0x40016AC0, 0, 0x0000D1FC }, /* char/nin09/motem2.dat */
                { lbl_1_rodata_518C, 0x400123B4, 0, 0x0000B4DC }, /* char/nin09/motec2.dat */
                { lbl_1_rodata_51A4, 0x40024998, 0, 0x000176D0 }, /* char/nin09/motpm2.dat */
            },
            { /* Character 10 */
                { lbl_1_rodata_19D4, 0x40020F10, 0, 0x000147E0 }, /* char/nin10/model0.dat */
                { lbl_1_rodata_19EC, 0x400124A0, 0, 0x0000C3F4 }, /* char/nin10/model1.dat */
                { lbl_1_rodata_51BC, 0x400781B0, 0, 0x000503D0 }, /* char/nin10/motb2.dat */
                { lbl_1_rodata_51D4, 0x40031DC0, 0, 0x00020478 }, /* char/nin10/motr2.dat */
                { lbl_1_rodata_51EC, 0x4006F6A4, 0, 0x000474BC }, /* char/nin10/motf2.dat */
                { lbl_1_rodata_5204, 0x4004A76A, 0, 0x000323A0 }, /* char/nin10/motp2.dat */
                { lbl_1_rodata_521C, 0x400045B8, 0, 0x00002A84 }, /* char/nin10/motc2.dat */
                { lbl_1_rodata_5234, 0x40053C9C, 0, 0x00036ED4 }, /* char/nin10/mote2.dat */
                { lbl_1_rodata_1A7C, 0x400336E0, 0, 0x0001FB54 }, /* char/nin10/moto.dat */
                { lbl_1_rodata_524C, 0x40045274, 0, 0x0002CA68 }, /* char/nin10/motbs2.dat */
                { lbl_1_rodata_5264, 0x4005D642, 0, 0x0003E028 }, /* char/nin10/motbt2.dat */
                { lbl_1_rodata_527C, 0x40022E6C, 0, 0x000165FC }, /* char/nin10/motrt2.dat */
                { lbl_1_rodata_5294, 0x4000D904, 0, 0x00007970 }, /* char/nin10/motrm2.dat */
                { lbl_1_rodata_52AC, 0x4003A402, 0, 0x00022C60 }, /* char/nin10/motfm2.dat */
                { lbl_1_rodata_52C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin10/motrtoy2.dat */
                { lbl_1_rodata_52DC, 0x40012FA4, 0, 0x0000B900 }, /* char/nin10/motes2.dat */
                { lbl_1_rodata_52F4, 0x4002EF92, 0, 0x0001E018 }, /* char/nin10/motem2.dat */
                { lbl_1_rodata_530C, 0x4001F4E2, 0, 0x000141D0 }, /* char/nin10/motec2.dat */
                { lbl_1_rodata_5324, 0x400343CA, 0, 0x00022780 }, /* char/nin10/motpm2.dat */
            },
            { /* Character 11 */
                { lbl_1_rodata_1B80, 0x4001F64C, 0, 0x00017088 }, /* char/nin11/model0.dat */
                { lbl_1_rodata_1B98, 0x40012BE0, 0, 0x0000CC14 }, /* char/nin11/model1.dat */
                { lbl_1_rodata_533C, 0x40068578, 0, 0x00046BB4 }, /* char/nin11/motb2.dat */
                { lbl_1_rodata_5354, 0x40031280, 0, 0x0002089C }, /* char/nin11/motr2.dat */
                { lbl_1_rodata_536C, 0x40069882, 0, 0x000445B0 }, /* char/nin11/motf2.dat */
                { lbl_1_rodata_5384, 0x4003D6AA, 0, 0x00029480 }, /* char/nin11/motp2.dat */
                { lbl_1_rodata_539C, 0x40004B94, 0, 0x00003224 }, /* char/nin11/motc2.dat */
                { lbl_1_rodata_53B4, 0x4003BBE2, 0, 0x000282E0 }, /* char/nin11/mote2.dat */
                { lbl_1_rodata_1C28, 0x400336E0, 0, 0x0001FB54 }, /* char/nin11/moto.dat */
                { lbl_1_rodata_53CC, 0x40040560, 0, 0x0002A4A0 }, /* char/nin11/motbs2.dat */
                { lbl_1_rodata_53E4, 0x40051990, 0, 0x000369E4 }, /* char/nin11/motbt2.dat */
                { lbl_1_rodata_53FC, 0x400203A2, 0, 0x00014828 }, /* char/nin11/motrt2.dat */
                { lbl_1_rodata_5414, 0x400101B6, 0, 0x00009564 }, /* char/nin11/motrm2.dat */
                { lbl_1_rodata_542C, 0x4003F2A8, 0, 0x00026994 }, /* char/nin11/motfm2.dat */
                { lbl_1_rodata_5444, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin11/motrtoy2.dat */
                { lbl_1_rodata_545C, 0x40014482, 0, 0x0000CC6C }, /* char/nin11/motes2.dat */
                { lbl_1_rodata_5474, 0x4002A7F4, 0, 0x0001BFE4 }, /* char/nin11/motem2.dat */
                { lbl_1_rodata_548C, 0x4000E6B8, 0, 0x00008B44 }, /* char/nin11/motec2.dat */
                { lbl_1_rodata_54A4, 0x4002EA98, 0, 0x0001EEC8 }, /* char/nin11/motpm2.dat */
            },
            { /* Character 12 */
                { lbl_1_rodata_1D2C, 0x40020FDC, 0, 0x00017938 }, /* char/nin12/model0.dat */
                { lbl_1_rodata_1D44, 0x4000DFC0, 0, 0x0000A1FC }, /* char/nin12/model1.dat */
                { lbl_1_rodata_54BC, 0x40049138, 0, 0x0002F164 }, /* char/nin12/motb2.dat */
                { lbl_1_rodata_54D4, 0x40031382, 0, 0x0001F8DC }, /* char/nin12/motr2.dat */
                { lbl_1_rodata_54EC, 0x4005105A, 0, 0x00030DEC }, /* char/nin12/motf2.dat */
                { lbl_1_rodata_5504, 0x4002C1C6, 0, 0x0001CC24 }, /* char/nin12/motp2.dat */
                { lbl_1_rodata_551C, 0x40002E32, 0, 0x00001974 }, /* char/nin12/motc2.dat */
                { lbl_1_rodata_5534, 0x4001E428, 0, 0x00010C08 }, /* char/nin12/mote2.dat */
                { lbl_1_rodata_1DD4, 0x400336E0, 0, 0x0001FB54 }, /* char/nin12/moto.dat */
                { lbl_1_rodata_554C, 0x4002E522, 0, 0x0001CD78 }, /* char/nin12/motbs2.dat */
                { lbl_1_rodata_5564, 0x40034EF2, 0, 0x00021214 }, /* char/nin12/motbt2.dat */
                { lbl_1_rodata_557C, 0x40028D72, 0, 0x0001A2BC }, /* char/nin12/motrt2.dat */
                { lbl_1_rodata_5594, 0x40010670, 0, 0x000094DC }, /* char/nin12/motrm2.dat */
                { lbl_1_rodata_55AC, 0x4002E65C, 0, 0x0001A2F0 }, /* char/nin12/motfm2.dat */
                { lbl_1_rodata_55C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin12/motrtoy2.dat */
                { lbl_1_rodata_55DC, 0x400094FC, 0, 0x00004898 }, /* char/nin12/motes2.dat */
                { lbl_1_rodata_55F4, 0x4001327A, 0, 0x0000AE18 }, /* char/nin12/motem2.dat */
                { lbl_1_rodata_560C, 0x4000C15C, 0, 0x00005F60 }, /* char/nin12/motec2.dat */
                { lbl_1_rodata_5624, 0x40026034, 0, 0x00018D34 }, /* char/nin12/motpm2.dat */
            },
            { /* Character 13 */
                { lbl_1_rodata_1ED8, 0x400195B0, 0, 0x0000F888 }, /* char/nin13/model0.dat */
                { lbl_1_rodata_1EF0, 0x4000E380, 0, 0x00009378 }, /* char/nin13/model1.dat */
                { lbl_1_rodata_563C, 0x40040FD2, 0, 0x000288D0 }, /* char/nin13/motb2.dat */
                { lbl_1_rodata_5654, 0x40028B14, 0, 0x00018898 }, /* char/nin13/motr2.dat */
                { lbl_1_rodata_566C, 0x4004970A, 0, 0x0002BF80 }, /* char/nin13/motf2.dat */
                { lbl_1_rodata_5684, 0x40027110, 0, 0x00019234 }, /* char/nin13/motp2.dat */
                { lbl_1_rodata_569C, 0x40003240, 0, 0x00001D98 }, /* char/nin13/motc2.dat */
                { lbl_1_rodata_56B4, 0x40021204, 0, 0x000126C4 }, /* char/nin13/mote2.dat */
                { lbl_1_rodata_1F80, 0x400336E0, 0, 0x0001FB54 }, /* char/nin13/moto.dat */
                { lbl_1_rodata_56CC, 0x400287E0, 0, 0x000185F8 }, /* char/nin13/motbs2.dat */
                { lbl_1_rodata_56E4, 0x40034F7C, 0, 0x000208EC }, /* char/nin13/motbt2.dat */
                { lbl_1_rodata_56FC, 0x4001C13E, 0, 0x000103B4 }, /* char/nin13/motrt2.dat */
                { lbl_1_rodata_5714, 0x4000A8D6, 0, 0x000053E4 }, /* char/nin13/motrm2.dat */
                { lbl_1_rodata_572C, 0x4002C7BC, 0, 0x00018900 }, /* char/nin13/motfm2.dat */
                { lbl_1_rodata_5744, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin13/motrtoy2.dat */
                { lbl_1_rodata_575C, 0x4000A956, 0, 0x000058FC }, /* char/nin13/motes2.dat */
                { lbl_1_rodata_5774, 0x400153CE, 0, 0x0000BDEC }, /* char/nin13/motem2.dat */
                { lbl_1_rodata_578C, 0x4000C1D4, 0, 0x00006160 }, /* char/nin13/motec2.dat */
                { lbl_1_rodata_57A4, 0x4001F8E2, 0, 0x00013EC8 }, /* char/nin13/motpm2.dat */
            },
            { /* Character 14 */
                { lbl_1_rodata_2084, 0x40015CE0, 0, 0x0000E0D0 }, /* char/nin14/model0.dat */
                { lbl_1_rodata_209C, 0x40010700, 0, 0x00009E1C }, /* char/nin14/model1.dat */
                { lbl_1_rodata_57BC, 0x400263BC, 0, 0x00017774 }, /* char/nin14/motb2.dat */
                { lbl_1_rodata_57D4, 0x40011560, 0, 0x00009CA8 }, /* char/nin14/motr2.dat */
                { lbl_1_rodata_57EC, 0x4002BEEE, 0, 0x000182D8 }, /* char/nin14/motf2.dat */
                { lbl_1_rodata_5804, 0x40018D02, 0, 0x0000FEC8 }, /* char/nin14/motp2.dat */
                { lbl_1_rodata_581C, 0x40003542, 0, 0x00002188 }, /* char/nin14/motc2.dat */
                { lbl_1_rodata_5834, 0x400111D2, 0, 0x00009B94 }, /* char/nin14/mote2.dat */
                { lbl_1_rodata_212C, 0x400338F0, 0, 0x0001FCB0 }, /* char/nin14/moto.dat */
                { lbl_1_rodata_584C, 0x40017428, 0, 0x0000C900 }, /* char/nin14/motbs2.dat */
                { lbl_1_rodata_5864, 0x4002243A, 0, 0x000147AC }, /* char/nin14/motbt2.dat */
                { lbl_1_rodata_587C, 0x40010B90, 0, 0x000092D8 }, /* char/nin14/motrt2.dat */
                { lbl_1_rodata_5894, 0x40008F30, 0, 0x0000453C }, /* char/nin14/motrm2.dat */
                { lbl_1_rodata_58AC, 0x4001D1D0, 0, 0x0000EAF8 }, /* char/nin14/motfm2.dat */
                { lbl_1_rodata_58C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin14/motrtoy2.dat */
                { lbl_1_rodata_58DC, 0x40007FCC, 0, 0x00003DD4 }, /* char/nin14/motes2.dat */
                { lbl_1_rodata_58F4, 0x4000F10A, 0, 0x000088EC }, /* char/nin14/motem2.dat */
                { lbl_1_rodata_590C, 0x40006260, 0, 0x000029C8 }, /* char/nin14/motec2.dat */
                { lbl_1_rodata_5924, 0x40018028, 0, 0x0000F504 }, /* char/nin14/motpm2.dat */
            },
            { /* Character 15 */
                { lbl_1_rodata_2230, 0x40019EF0, 0, 0x00010BDC }, /* char/nin15/model0.dat */
                { lbl_1_rodata_2248, 0x400118C0, 0, 0x0000A8D8 }, /* char/nin15/model1.dat */
                { lbl_1_rodata_593C, 0x40057EF6, 0, 0x00037E90 }, /* char/nin15/motb2.dat */
                { lbl_1_rodata_5954, 0x4002D4BA, 0, 0x0001B2E8 }, /* char/nin15/motr2.dat */
                { lbl_1_rodata_596C, 0x4005F900, 0, 0x00039650 }, /* char/nin15/motf2.dat */
                { lbl_1_rodata_5984, 0x4003328A, 0, 0x00020D0C }, /* char/nin15/motp2.dat */
                { lbl_1_rodata_599C, 0x4000445C, 0, 0x00002914 }, /* char/nin15/motc2.dat */
                { lbl_1_rodata_59B4, 0x4002BB78, 0, 0x000198BC }, /* char/nin15/mote2.dat */
                { lbl_1_rodata_22D8, 0x400336E0, 0, 0x0001FB54 }, /* char/nin15/moto.dat */
                { lbl_1_rodata_59CC, 0x400367B0, 0, 0x000215C8 }, /* char/nin15/motbs2.dat */
                { lbl_1_rodata_59E4, 0x40046816, 0, 0x0002C1C0 }, /* char/nin15/motbt2.dat */
                { lbl_1_rodata_59FC, 0x40020532, 0, 0x00013118 }, /* char/nin15/motrt2.dat */
                { lbl_1_rodata_5A14, 0x4000D9C4, 0, 0x000071A8 }, /* char/nin15/motrm2.dat */
                { lbl_1_rodata_5A2C, 0x400348B2, 0, 0x0001DC44 }, /* char/nin15/motfm2.dat */
                { lbl_1_rodata_5A44, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin15/motrtoy2.dat */
                { lbl_1_rodata_5A5C, 0x4000CEF0, 0, 0x00007364 }, /* char/nin15/motes2.dat */
                { lbl_1_rodata_5A74, 0x4001BA58, 0, 0x00010264 }, /* char/nin15/motem2.dat */
                { lbl_1_rodata_5A8C, 0x4000D9EA, 0, 0x00006DA0 }, /* char/nin15/motec2.dat */
                { lbl_1_rodata_5AA4, 0x4002A708, 0, 0x0001B308 }, /* char/nin15/motpm2.dat */
            },
            { /* Character 16 */
                { lbl_1_rodata_23DC, 0x40016320, 0, 0x0000E1B8 }, /* char/nin16/model0.dat */
                { lbl_1_rodata_23F4, 0x40012C40, 0, 0x0000B6EC }, /* char/nin16/model1.dat */
                { lbl_1_rodata_5ABC, 0x400458E4, 0, 0x0002A024 }, /* char/nin16/motb2.dat */
                { lbl_1_rodata_5AD4, 0x40020E66, 0, 0x00012FA0 }, /* char/nin16/motr2.dat */
                { lbl_1_rodata_5AEC, 0x4004D5C8, 0, 0x0002C2FC }, /* char/nin16/motf2.dat */
                { lbl_1_rodata_5B04, 0x40027776, 0, 0x000171A4 }, /* char/nin16/motp2.dat */
                { lbl_1_rodata_5B1C, 0x400032EC, 0, 0x00001EDC }, /* char/nin16/motc2.dat */
                { lbl_1_rodata_5B34, 0x4001F090, 0, 0x000107BC }, /* char/nin16/mote2.dat */
                { lbl_1_rodata_2484, 0x400336E0, 0, 0x0001FB54 }, /* char/nin16/moto.dat */
                { lbl_1_rodata_5B4C, 0x4002A278, 0, 0x000180AC }, /* char/nin16/motbs2.dat */
                { lbl_1_rodata_5B64, 0x400360EE, 0, 0x0002033C }, /* char/nin16/motbt2.dat */
                { lbl_1_rodata_5B7C, 0x4001768C, 0, 0x0000D18C }, /* char/nin16/motrt2.dat */
                { lbl_1_rodata_5B94, 0x4000BB46, 0, 0x00005F20 }, /* char/nin16/motrm2.dat */
                { lbl_1_rodata_5BAC, 0x4002C576, 0, 0x00017A08 }, /* char/nin16/motfm2.dat */
                { lbl_1_rodata_5BC4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin16/motrtoy2.dat */
                { lbl_1_rodata_5BDC, 0x4000A4DC, 0, 0x00005138 }, /* char/nin16/motes2.dat */
                { lbl_1_rodata_5BF4, 0x4001464C, 0, 0x0000B2AC }, /* char/nin16/motem2.dat */
                { lbl_1_rodata_5C0C, 0x4000A8BE, 0, 0x00004E84 }, /* char/nin16/motec2.dat */
                { lbl_1_rodata_5C24, 0x40020A94, 0, 0x000128C4 }, /* char/nin16/motpm2.dat */
            },
            { /* Character 17 */
                { lbl_1_rodata_2588, 0x4001D724, 0, 0x00012518 }, /* char/nin17/model0.dat */
                { lbl_1_rodata_25A0, 0x40012F00, 0, 0x0000AB08 }, /* char/nin17/model1.dat */
                { lbl_1_rodata_5C3C, 0x4005D366, 0, 0x0003C424 }, /* char/nin17/motb2.dat */
                { lbl_1_rodata_5C54, 0x4002DF2C, 0, 0x0001C508 }, /* char/nin17/motr2.dat */
                { lbl_1_rodata_5C6C, 0x40060B9A, 0, 0x0003A5D4 }, /* char/nin17/motf2.dat */
                { lbl_1_rodata_5C84, 0x400380CE, 0, 0x000246B0 }, /* char/nin17/motp2.dat */
                { lbl_1_rodata_5C9C, 0x40004A8E, 0, 0x000030B4 }, /* char/nin17/motc2.dat */
                { lbl_1_rodata_5CB4, 0x400298A0, 0, 0x00019DFC }, /* char/nin17/mote2.dat */
                { lbl_1_rodata_2630, 0x400336E0, 0, 0x0001FB54 }, /* char/nin17/moto.dat */
                { lbl_1_rodata_5CCC, 0x40036B26, 0, 0x00021F44 }, /* char/nin17/motbs2.dat */
                { lbl_1_rodata_5CE4, 0x4004DA60, 0, 0x00031808 }, /* char/nin17/motbt2.dat */
                { lbl_1_rodata_5CFC, 0x40021438, 0, 0x000139F8 }, /* char/nin17/motrt2.dat */
                { lbl_1_rodata_5D14, 0x4000CF50, 0, 0x00006E08 }, /* char/nin17/motrm2.dat */
                { lbl_1_rodata_5D2C, 0x40033E76, 0, 0x0001DDE8 }, /* char/nin17/motfm2.dat */
                { lbl_1_rodata_5D44, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin17/motrtoy2.dat */
                { lbl_1_rodata_5D5C, 0x4000C0B2, 0, 0x00006B48 }, /* char/nin17/motes2.dat */
                { lbl_1_rodata_5D74, 0x4001AFF8, 0, 0x00010BD8 }, /* char/nin17/motem2.dat */
                { lbl_1_rodata_5D8C, 0x4000C984, 0, 0x000066D0 }, /* char/nin17/motec2.dat */
                { lbl_1_rodata_5DA4, 0x4002D3D6, 0, 0x0001D1DC }, /* char/nin17/motpm2.dat */
            },
            { /* Character 18 */
                { lbl_1_rodata_2734, 0x40017DE0, 0, 0x00010298 }, /* char/nin18/model0.dat */
                { lbl_1_rodata_274C, 0x4000F020, 0, 0x00008B10 }, /* char/nin18/model1.dat */
                { lbl_1_rodata_5DBC, 0x4003CBF8, 0, 0x00026744 }, /* char/nin18/motb2.dat */
                { lbl_1_rodata_5DD4, 0x40021AE4, 0, 0x00014CF8 }, /* char/nin18/motr2.dat */
                { lbl_1_rodata_5DEC, 0x40053E92, 0, 0x000335AC }, /* char/nin18/motf2.dat */
                { lbl_1_rodata_5E04, 0x400283FA, 0, 0x000198E0 }, /* char/nin18/motp2.dat */
                { lbl_1_rodata_5E1C, 0x4000487E, 0, 0x00002F20 }, /* char/nin18/motc2.dat */
                { lbl_1_rodata_5E34, 0x4001D696, 0, 0x00011754 }, /* char/nin18/mote2.dat */
                { lbl_1_rodata_27DC, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin18/moto.dat */
                { lbl_1_rodata_5E4C, 0x4002596A, 0, 0x00016CB4 }, /* char/nin18/motbs2.dat */
                { lbl_1_rodata_5E64, 0x40032728, 0, 0x0001F8E4 }, /* char/nin18/motbt2.dat */
                { lbl_1_rodata_5E7C, 0x4001969E, 0, 0x0000F278 }, /* char/nin18/motrt2.dat */
                { lbl_1_rodata_5E94, 0x4000BB26, 0, 0x000063F8 }, /* char/nin18/motrm2.dat */
                { lbl_1_rodata_5EAC, 0x40030CB0, 0, 0x0001C030 }, /* char/nin18/motfm2.dat */
                { lbl_1_rodata_5EC4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin18/motrtoy2.dat */
                { lbl_1_rodata_5EDC, 0x4000BCBA, 0, 0x00006588 }, /* char/nin18/motes2.dat */
                { lbl_1_rodata_5EF4, 0x40015AB0, 0, 0x0000CE94 }, /* char/nin18/motem2.dat */
                { lbl_1_rodata_5F0C, 0x40006E06, 0, 0x00003464 }, /* char/nin18/motec2.dat */
                { lbl_1_rodata_5F24, 0x40021344, 0, 0x00014A5C }, /* char/nin18/motpm2.dat */
            },
            { /* Character 19 */
                { lbl_1_rodata_28E0, 0x4001ABB8, 0, 0x0001390C }, /* char/nin19/model0.dat */
                { lbl_1_rodata_28F8, 0x4000D5C0, 0, 0x00008CF0 }, /* char/nin19/model1.dat */
                { lbl_1_rodata_5F3C, 0x400511C0, 0, 0x00033070 }, /* char/nin19/motb2.dat */
                { lbl_1_rodata_5F54, 0x40029DF6, 0, 0x0001A77C }, /* char/nin19/motr2.dat */
                { lbl_1_rodata_5F6C, 0x40056008, 0, 0x000356FC }, /* char/nin19/motf2.dat */
                { lbl_1_rodata_5F84, 0x40031126, 0, 0x00020050 }, /* char/nin19/motp2.dat */
                { lbl_1_rodata_5F9C, 0x40003046, 0, 0x00001CF4 }, /* char/nin19/motc2.dat */
                { lbl_1_rodata_5FB4, 0x4001E068, 0, 0x00011720 }, /* char/nin19/mote2.dat */
                { lbl_1_rodata_2988, 0x400336E0, 0, 0x0001FB54 }, /* char/nin19/moto.dat */
                { lbl_1_rodata_5FCC, 0x4002C38C, 0, 0x0001A994 }, /* char/nin19/motbs2.dat */
                { lbl_1_rodata_5FE4, 0x40045058, 0, 0x0002B49C }, /* char/nin19/motbt2.dat */
                { lbl_1_rodata_5FFC, 0x4001D1F8, 0, 0x00011ED0 }, /* char/nin19/motrt2.dat */
                { lbl_1_rodata_6014, 0x4000BB9E, 0, 0x00006454 }, /* char/nin19/motrm2.dat */
                { lbl_1_rodata_602C, 0x4002FF30, 0, 0x0001B748 }, /* char/nin19/motfm2.dat */
                { lbl_1_rodata_6044, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin19/motrtoy2.dat */
                { lbl_1_rodata_605C, 0x4000A028, 0, 0x00005460 }, /* char/nin19/motes2.dat */
                { lbl_1_rodata_6074, 0x40012554, 0, 0x0000AEBC }, /* char/nin19/motem2.dat */
                { lbl_1_rodata_608C, 0x4000B274, 0, 0x00005774 }, /* char/nin19/motec2.dat */
                { lbl_1_rodata_60A4, 0x40026860, 0, 0x00019188 }, /* char/nin19/motpm2.dat */
            },
            { /* Character 20 */
                { lbl_1_rodata_2A8C, 0x40022D3C, 0, 0x00019184 }, /* char/nin20/model0.dat */
                { lbl_1_rodata_2AA4, 0x4000FD40, 0, 0x0000B93C }, /* char/nin20/model1.dat */
                { lbl_1_rodata_60BC, 0x4003B996, 0, 0x00025900 }, /* char/nin20/motb2.dat */
                { lbl_1_rodata_60D4, 0x400229E2, 0, 0x000147AC }, /* char/nin20/motr2.dat */
                { lbl_1_rodata_60EC, 0x4003FFC8, 0, 0x000257DC }, /* char/nin20/motf2.dat */
                { lbl_1_rodata_6104, 0x4002C386, 0, 0x0001C328 }, /* char/nin20/motp2.dat */
                { lbl_1_rodata_611C, 0x40002F9A, 0, 0x00001A28 }, /* char/nin20/motc2.dat */
                { lbl_1_rodata_6134, 0x400182F0, 0, 0x0000CC9C }, /* char/nin20/mote2.dat */
                { lbl_1_rodata_2B34, 0x400336E0, 0, 0x0001FB54 }, /* char/nin20/moto.dat */
                { lbl_1_rodata_614C, 0x400213EE, 0, 0x00013540 }, /* char/nin20/motbs2.dat */
                { lbl_1_rodata_6164, 0x40031ECA, 0, 0x0001F04C }, /* char/nin20/motbt2.dat */
                { lbl_1_rodata_617C, 0x40018A28, 0, 0x0000E00C }, /* char/nin20/motrt2.dat */
                { lbl_1_rodata_6194, 0x4000BDEA, 0, 0x000061F8 }, /* char/nin20/motrm2.dat */
                { lbl_1_rodata_61AC, 0x40024616, 0, 0x000130CC }, /* char/nin20/motfm2.dat */
                { lbl_1_rodata_61C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin20/motrtoy2.dat */
                { lbl_1_rodata_61DC, 0x40007B86, 0, 0x000039A8 }, /* char/nin20/motes2.dat */
                { lbl_1_rodata_61F4, 0x4000F814, 0, 0x0000831C }, /* char/nin20/motem2.dat */
                { lbl_1_rodata_620C, 0x4000A68C, 0, 0x00004D44 }, /* char/nin20/motec2.dat */
                { lbl_1_rodata_6224, 0x400246A6, 0, 0x00017314 }, /* char/nin20/motpm2.dat */
            },
            { /* Character 21 */
                { lbl_1_rodata_2C38, 0x4001881C, 0, 0x00010B50 }, /* char/nin21/model0.dat */
                { lbl_1_rodata_2C50, 0x4000F500, 0, 0x00009DA8 }, /* char/nin21/model1.dat */
                { lbl_1_rodata_623C, 0x4005781C, 0, 0x00037718 }, /* char/nin21/motb2.dat */
                { lbl_1_rodata_6254, 0x400275C6, 0, 0x00017994 }, /* char/nin21/motr2.dat */
                { lbl_1_rodata_626C, 0x400537C0, 0, 0x0003152C }, /* char/nin21/motf2.dat */
                { lbl_1_rodata_6284, 0x4002D706, 0, 0x0001C6C4 }, /* char/nin21/motp2.dat */
                { lbl_1_rodata_629C, 0x400033A0, 0, 0x00001CF4 }, /* char/nin21/motc2.dat */
                { lbl_1_rodata_62B4, 0x40027F1A, 0, 0x00018568 }, /* char/nin21/mote2.dat */
                { lbl_1_rodata_2CE0, 0x4004F674, 0, 0x0002E878 }, /* char/nin21/moto.dat */
                { lbl_1_rodata_62CC, 0x4003316A, 0, 0x0001EF94 }, /* char/nin21/motbs2.dat */
                { lbl_1_rodata_62E4, 0x40044332, 0, 0x0002A1E0 }, /* char/nin21/motbt2.dat */
                { lbl_1_rodata_62FC, 0x40019734, 0, 0x0000EEC4 }, /* char/nin21/motrt2.dat */
                { lbl_1_rodata_6314, 0x4000BA08, 0, 0x0000610C }, /* char/nin21/motrm2.dat */
                { lbl_1_rodata_632C, 0x4002BD48, 0, 0x00017EE0 }, /* char/nin21/motfm2.dat */
                { lbl_1_rodata_6344, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin21/motrtoy2.dat */
                { lbl_1_rodata_635C, 0x4000D3D6, 0, 0x00007510 }, /* char/nin21/motes2.dat */
                { lbl_1_rodata_6374, 0x4002146A, 0, 0x000147E0 }, /* char/nin21/motem2.dat */
                { lbl_1_rodata_638C, 0x40009344, 0, 0x00004C7C }, /* char/nin21/motec2.dat */
                { lbl_1_rodata_63A4, 0x40024B40, 0, 0x000170B8 }, /* char/nin21/motpm2.dat */
            },
            { /* Character 22 */
                { lbl_1_rodata_2DE4, 0x400176FC, 0, 0x0000FEA4 }, /* char/nin22/model0.dat */
                { lbl_1_rodata_2DFC, 0x4000F500, 0, 0x00009D94 }, /* char/nin22/model1.dat */
                { lbl_1_rodata_623C, 0x4005781C, 0, 0x00037718 }, /* char/nin21/motb2.dat */
                { lbl_1_rodata_6254, 0x400275C6, 0, 0x00017994 }, /* char/nin21/motr2.dat */
                { lbl_1_rodata_626C, 0x400537C0, 0, 0x0003152C }, /* char/nin21/motf2.dat */
                { lbl_1_rodata_6284, 0x4002D706, 0, 0x0001C6C4 }, /* char/nin21/motp2.dat */
                { lbl_1_rodata_629C, 0x400033A0, 0, 0x00001CF4 }, /* char/nin21/motc2.dat */
                { lbl_1_rodata_62B4, 0x40027F1A, 0, 0x00018568 }, /* char/nin21/mote2.dat */
                { lbl_1_rodata_2CE0, 0x4004F674, 0, 0x0002E878 }, /* char/nin21/moto.dat */
                { lbl_1_rodata_62CC, 0x4003316A, 0, 0x0001EF94 }, /* char/nin21/motbs2.dat */
                { lbl_1_rodata_62E4, 0x40044332, 0, 0x0002A1E0 }, /* char/nin21/motbt2.dat */
                { lbl_1_rodata_62FC, 0x40019734, 0, 0x0000EEC4 }, /* char/nin21/motrt2.dat */
                { lbl_1_rodata_6314, 0x4000BA08, 0, 0x0000610C }, /* char/nin21/motrm2.dat */
                { lbl_1_rodata_632C, 0x4002BD48, 0, 0x00017EE0 }, /* char/nin21/motfm2.dat */
                { lbl_1_rodata_6344, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin21/motrtoy2.dat */
                { lbl_1_rodata_635C, 0x4000D3D6, 0, 0x00007510 }, /* char/nin21/motes2.dat */
                { lbl_1_rodata_6374, 0x4002146A, 0, 0x000147E0 }, /* char/nin21/motem2.dat */
                { lbl_1_rodata_638C, 0x40009344, 0, 0x00004C7C }, /* char/nin21/motec2.dat */
                { lbl_1_rodata_63A4, 0x40024B40, 0, 0x000170B8 }, /* char/nin21/motpm2.dat */
            },
            { /* Character 23 */
                { lbl_1_rodata_2E14, 0x400176FC, 0, 0x0000FEA4 }, /* char/nin23/model0.dat */
                { lbl_1_rodata_2E2C, 0x4000F500, 0, 0x00009D90 }, /* char/nin23/model1.dat */
                { lbl_1_rodata_623C, 0x4005781C, 0, 0x00037718 }, /* char/nin21/motb2.dat */
                { lbl_1_rodata_6254, 0x400275C6, 0, 0x00017994 }, /* char/nin21/motr2.dat */
                { lbl_1_rodata_626C, 0x400537C0, 0, 0x0003152C }, /* char/nin21/motf2.dat */
                { lbl_1_rodata_6284, 0x4002D706, 0, 0x0001C6C4 }, /* char/nin21/motp2.dat */
                { lbl_1_rodata_629C, 0x400033A0, 0, 0x00001CF4 }, /* char/nin21/motc2.dat */
                { lbl_1_rodata_62B4, 0x40027F1A, 0, 0x00018568 }, /* char/nin21/mote2.dat */
                { lbl_1_rodata_2CE0, 0x4004F674, 0, 0x0002E878 }, /* char/nin21/moto.dat */
                { lbl_1_rodata_62CC, 0x4003316A, 0, 0x0001EF94 }, /* char/nin21/motbs2.dat */
                { lbl_1_rodata_62E4, 0x40044332, 0, 0x0002A1E0 }, /* char/nin21/motbt2.dat */
                { lbl_1_rodata_62FC, 0x40019734, 0, 0x0000EEC4 }, /* char/nin21/motrt2.dat */
                { lbl_1_rodata_6314, 0x4000BA08, 0, 0x0000610C }, /* char/nin21/motrm2.dat */
                { lbl_1_rodata_632C, 0x4002BD48, 0, 0x00017EE0 }, /* char/nin21/motfm2.dat */
                { lbl_1_rodata_6344, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin21/motrtoy2.dat */
                { lbl_1_rodata_635C, 0x4000D3D6, 0, 0x00007510 }, /* char/nin21/motes2.dat */
                { lbl_1_rodata_6374, 0x4002146A, 0, 0x000147E0 }, /* char/nin21/motem2.dat */
                { lbl_1_rodata_638C, 0x40009344, 0, 0x00004C7C }, /* char/nin21/motec2.dat */
                { lbl_1_rodata_63A4, 0x40024B40, 0, 0x000170B8 }, /* char/nin21/motpm2.dat */
            },
            { /* Character 24 */
                { lbl_1_rodata_2E44, 0x40011810, 0, 0x0000BAFC }, /* char/nin24/model0.dat */
                { lbl_1_rodata_2E5C, 0x4000BC80, 0, 0x00007764 }, /* char/nin24/model1.dat */
                { lbl_1_rodata_63BC, 0x4004A62A, 0, 0x0002FAF0 }, /* char/nin24/motb2.dat */
                { lbl_1_rodata_63D4, 0x40026690, 0, 0x0001806C }, /* char/nin24/motr2.dat */
                { lbl_1_rodata_63EC, 0x4005235C, 0, 0x00032A10 }, /* char/nin24/motf2.dat */
                { lbl_1_rodata_6404, 0x4002B7DC, 0, 0x0001BC18 }, /* char/nin24/motp2.dat */
                { lbl_1_rodata_641C, 0x40002620, 0, 0x00001438 }, /* char/nin24/motc2.dat */
                { lbl_1_rodata_6434, 0x4001E502, 0, 0x00011E68 }, /* char/nin24/mote2.dat */
                { lbl_1_rodata_2EEC, 0x4009C7A4, 0, 0x0005C22C }, /* char/nin24/moto.dat */
                { lbl_1_rodata_644C, 0x4002E758, 0, 0x0001C634 }, /* char/nin24/motbs2.dat */
                { lbl_1_rodata_6464, 0x4003AD24, 0, 0x00025248 }, /* char/nin24/motbt2.dat */
                { lbl_1_rodata_647C, 0x40019A3C, 0, 0x0000F4A0 }, /* char/nin24/motrt2.dat */
                { lbl_1_rodata_6494, 0x4000A1D0, 0, 0x000051CC }, /* char/nin24/motrm2.dat */
                { lbl_1_rodata_64AC, 0x4002D9DC, 0, 0x00019D60 }, /* char/nin24/motfm2.dat */
                { lbl_1_rodata_64C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin24/motrtoy2.dat */
                { lbl_1_rodata_64DC, 0x400094DA, 0, 0x00004DC0 }, /* char/nin24/motes2.dat */
                { lbl_1_rodata_64F4, 0x400141EC, 0, 0x0000C3D4 }, /* char/nin24/motem2.dat */
                { lbl_1_rodata_650C, 0x4000BBA0, 0, 0x00005C40 }, /* char/nin24/motec2.dat */
                { lbl_1_rodata_6524, 0x40021A5E, 0, 0x000153A4 }, /* char/nin24/motpm2.dat */
            },
            { /* Character 25 */
                { lbl_1_rodata_2FF0, 0x40011810, 0, 0x0000BB1C }, /* char/nin25/model0.dat */
                { lbl_1_rodata_3008, 0x4000BC80, 0, 0x00007784 }, /* char/nin25/model1.dat */
                { lbl_1_rodata_63BC, 0x4004A62A, 0, 0x0002FAF0 }, /* char/nin24/motb2.dat */
                { lbl_1_rodata_63D4, 0x40026690, 0, 0x0001806C }, /* char/nin24/motr2.dat */
                { lbl_1_rodata_63EC, 0x4005235C, 0, 0x00032A10 }, /* char/nin24/motf2.dat */
                { lbl_1_rodata_6404, 0x4002B7DC, 0, 0x0001BC18 }, /* char/nin24/motp2.dat */
                { lbl_1_rodata_641C, 0x40002620, 0, 0x00001438 }, /* char/nin24/motc2.dat */
                { lbl_1_rodata_6434, 0x4001E502, 0, 0x00011E68 }, /* char/nin24/mote2.dat */
                { lbl_1_rodata_2EEC, 0x4009C7A4, 0, 0x0005C22C }, /* char/nin24/moto.dat */
                { lbl_1_rodata_644C, 0x4002E758, 0, 0x0001C634 }, /* char/nin24/motbs2.dat */
                { lbl_1_rodata_6464, 0x4003AD24, 0, 0x00025248 }, /* char/nin24/motbt2.dat */
                { lbl_1_rodata_647C, 0x40019A3C, 0, 0x0000F4A0 }, /* char/nin24/motrt2.dat */
                { lbl_1_rodata_6494, 0x4000A1D0, 0, 0x000051CC }, /* char/nin24/motrm2.dat */
                { lbl_1_rodata_64AC, 0x4002D9DC, 0, 0x00019D60 }, /* char/nin24/motfm2.dat */
                { lbl_1_rodata_64C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin24/motrtoy2.dat */
                { lbl_1_rodata_64DC, 0x400094DA, 0, 0x00004DC0 }, /* char/nin24/motes2.dat */
                { lbl_1_rodata_64F4, 0x400141EC, 0, 0x0000C3D4 }, /* char/nin24/motem2.dat */
                { lbl_1_rodata_650C, 0x4000BBA0, 0, 0x00005C40 }, /* char/nin24/motec2.dat */
                { lbl_1_rodata_6524, 0x40021A5E, 0, 0x000153A4 }, /* char/nin24/motpm2.dat */
            },
            { /* Character 26 */
                { lbl_1_rodata_3020, 0x40011810, 0, 0x0000BB48 }, /* char/nin26/model0.dat */
                { lbl_1_rodata_3038, 0x4000BC80, 0, 0x000077B0 }, /* char/nin26/model1.dat */
                { lbl_1_rodata_63BC, 0x4004A62A, 0, 0x0002FAF0 }, /* char/nin24/motb2.dat */
                { lbl_1_rodata_63D4, 0x40026690, 0, 0x0001806C }, /* char/nin24/motr2.dat */
                { lbl_1_rodata_63EC, 0x4005235C, 0, 0x00032A10 }, /* char/nin24/motf2.dat */
                { lbl_1_rodata_6404, 0x4002B7DC, 0, 0x0001BC18 }, /* char/nin24/motp2.dat */
                { lbl_1_rodata_641C, 0x40002620, 0, 0x00001438 }, /* char/nin24/motc2.dat */
                { lbl_1_rodata_6434, 0x4001E502, 0, 0x00011E68 }, /* char/nin24/mote2.dat */
                { lbl_1_rodata_2EEC, 0x4009C7A4, 0, 0x0005C22C }, /* char/nin24/moto.dat */
                { lbl_1_rodata_644C, 0x4002E758, 0, 0x0001C634 }, /* char/nin24/motbs2.dat */
                { lbl_1_rodata_6464, 0x4003AD24, 0, 0x00025248 }, /* char/nin24/motbt2.dat */
                { lbl_1_rodata_647C, 0x40019A3C, 0, 0x0000F4A0 }, /* char/nin24/motrt2.dat */
                { lbl_1_rodata_6494, 0x4000A1D0, 0, 0x000051CC }, /* char/nin24/motrm2.dat */
                { lbl_1_rodata_64AC, 0x4002D9DC, 0, 0x00019D60 }, /* char/nin24/motfm2.dat */
                { lbl_1_rodata_64C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin24/motrtoy2.dat */
                { lbl_1_rodata_64DC, 0x400094DA, 0, 0x00004DC0 }, /* char/nin24/motes2.dat */
                { lbl_1_rodata_64F4, 0x400141EC, 0, 0x0000C3D4 }, /* char/nin24/motem2.dat */
                { lbl_1_rodata_650C, 0x4000BBA0, 0, 0x00005C40 }, /* char/nin24/motec2.dat */
                { lbl_1_rodata_6524, 0x40021A5E, 0, 0x000153A4 }, /* char/nin24/motpm2.dat */
            },
            { /* Character 27 */
                { lbl_1_rodata_3050, 0x4001A71C, 0, 0x0001128C }, /* char/nin27/model0.dat */
                { lbl_1_rodata_3068, 0x4000F8E0, 0, 0x000098E4 }, /* char/nin27/model1.dat */
                { lbl_1_rodata_653C, 0x4003D09E, 0, 0x00026BD8 }, /* char/nin27/motb2.dat */
                { lbl_1_rodata_6554, 0x4001CB5C, 0, 0x00011928 }, /* char/nin27/motr2.dat */
                { lbl_1_rodata_656C, 0x4004BA56, 0, 0x0002DB30 }, /* char/nin27/motf2.dat */
                { lbl_1_rodata_6584, 0x4001D9BA, 0, 0x0001275C }, /* char/nin27/motp2.dat */
                { lbl_1_rodata_659C, 0x400034E6, 0, 0x00001EF0 }, /* char/nin27/motc2.dat */
                { lbl_1_rodata_65B4, 0x4001B818, 0, 0x0000F9C8 }, /* char/nin27/mote2.dat */
                { lbl_1_rodata_30F8, 0x400336E0, 0, 0x0001FB54 }, /* char/nin27/moto.dat */
                { lbl_1_rodata_65CC, 0x40024AC6, 0, 0x000161B0 }, /* char/nin27/motbs2.dat */
                { lbl_1_rodata_65E4, 0x40033428, 0, 0x0001FF84 }, /* char/nin27/motbt2.dat */
                { lbl_1_rodata_65FC, 0x40013EBC, 0, 0x0000B978 }, /* char/nin27/motrt2.dat */
                { lbl_1_rodata_6614, 0x4000A3F0, 0, 0x000051B4 }, /* char/nin27/motrm2.dat */
                { lbl_1_rodata_662C, 0x40029748, 0, 0x00017464 }, /* char/nin27/motfm2.dat */
                { lbl_1_rodata_6644, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin27/motrtoy2.dat */
                { lbl_1_rodata_665C, 0x40008E8E, 0, 0x00004890 }, /* char/nin27/motes2.dat */
                { lbl_1_rodata_6674, 0x40010250, 0, 0x00009470 }, /* char/nin27/motem2.dat */
                { lbl_1_rodata_668C, 0x4000C09C, 0, 0x0000613C }, /* char/nin27/motec2.dat */
                { lbl_1_rodata_66A4, 0x40018694, 0, 0x0000F23C }, /* char/nin27/motpm2.dat */
            },
            { /* Character 28 */
                { lbl_1_rodata_31FC, 0x4001CE58, 0, 0x000132DC }, /* char/nin28/model0.dat */
                { lbl_1_rodata_3214, 0x4000FE80, 0, 0x0000A0FC }, /* char/nin28/model1.dat */
                { lbl_1_rodata_66BC, 0x4003EA32, 0, 0x00026D14 }, /* char/nin28/motb2.dat */
                { lbl_1_rodata_66D4, 0x4001ED2C, 0, 0x0001206C }, /* char/nin28/motr2.dat */
                { lbl_1_rodata_66EC, 0x4004EA54, 0, 0x0002EE10 }, /* char/nin28/motf2.dat */
                { lbl_1_rodata_6704, 0x4002275A, 0, 0x00015F34 }, /* char/nin28/motp2.dat */
                { lbl_1_rodata_671C, 0x40002CD0, 0, 0x00001A20 }, /* char/nin28/motc2.dat */
                { lbl_1_rodata_6734, 0x4001B8A4, 0, 0x0000F6B0 }, /* char/nin28/mote2.dat */
                { lbl_1_rodata_32A4, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin28/moto.dat */
                { lbl_1_rodata_674C, 0x40028976, 0, 0x0001830C }, /* char/nin28/motbs2.dat */
                { lbl_1_rodata_6764, 0x40034E38, 0, 0x00020530 }, /* char/nin28/motbt2.dat */
                { lbl_1_rodata_677C, 0x4001A288, 0, 0x0000F210 }, /* char/nin28/motrt2.dat */
                { lbl_1_rodata_6794, 0x4000C7EC, 0, 0x0000690C }, /* char/nin28/motrm2.dat */
                { lbl_1_rodata_67AC, 0x4002C5BA, 0, 0x00018BD0 }, /* char/nin28/motfm2.dat */
                { lbl_1_rodata_67C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin28/motrtoy2.dat */
                { lbl_1_rodata_67DC, 0x4000A3F8, 0, 0x000055E4 }, /* char/nin28/motes2.dat */
                { lbl_1_rodata_67F4, 0x40011862, 0, 0x0000A168 }, /* char/nin28/motem2.dat */
                { lbl_1_rodata_680C, 0x4000A984, 0, 0x00004FF8 }, /* char/nin28/motec2.dat */
                { lbl_1_rodata_6824, 0x4001E0E0, 0, 0x00012E10 }, /* char/nin28/motpm2.dat */
            },
            { /* Character 29 */
                { lbl_1_rodata_33A8, 0x400195B0, 0, 0x0000F9DC }, /* char/nin29/model0.dat */
                { lbl_1_rodata_33C0, 0x4000E380, 0, 0x0000961C }, /* char/nin29/model1.dat */
                { lbl_1_rodata_563C, 0x40040FD2, 0, 0x000288D0 }, /* char/nin13/motb2.dat */
                { lbl_1_rodata_5654, 0x40028B14, 0, 0x00018898 }, /* char/nin13/motr2.dat */
                { lbl_1_rodata_566C, 0x4004970A, 0, 0x0002BF80 }, /* char/nin13/motf2.dat */
                { lbl_1_rodata_5684, 0x40027110, 0, 0x00019234 }, /* char/nin13/motp2.dat */
                { lbl_1_rodata_569C, 0x40003240, 0, 0x00001D98 }, /* char/nin13/motc2.dat */
                { lbl_1_rodata_56B4, 0x40021204, 0, 0x000126C4 }, /* char/nin13/mote2.dat */
                { lbl_1_rodata_1F80, 0x400336E0, 0, 0x0001FB54 }, /* char/nin13/moto.dat */
                { lbl_1_rodata_56CC, 0x400287E0, 0, 0x000185F8 }, /* char/nin13/motbs2.dat */
                { lbl_1_rodata_56E4, 0x40034F7C, 0, 0x000208EC }, /* char/nin13/motbt2.dat */
                { lbl_1_rodata_56FC, 0x4001C13E, 0, 0x000103B4 }, /* char/nin13/motrt2.dat */
                { lbl_1_rodata_5714, 0x4000A8D6, 0, 0x000053E4 }, /* char/nin13/motrm2.dat */
                { lbl_1_rodata_572C, 0x4002C7BC, 0, 0x00018900 }, /* char/nin13/motfm2.dat */
                { lbl_1_rodata_5744, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin13/motrtoy2.dat */
                { lbl_1_rodata_575C, 0x4000A956, 0, 0x000058FC }, /* char/nin13/motes2.dat */
                { lbl_1_rodata_5774, 0x400153CE, 0, 0x0000BDEC }, /* char/nin13/motem2.dat */
                { lbl_1_rodata_578C, 0x4000C1D4, 0, 0x00006160 }, /* char/nin13/motec2.dat */
                { lbl_1_rodata_57A4, 0x4001F8E2, 0, 0x00013EC8 }, /* char/nin13/motpm2.dat */
            },
            { /* Character 30 */
                { lbl_1_rodata_33D8, 0x400195B0, 0, 0x0000F9BC }, /* char/nin30/model0.dat */
                { lbl_1_rodata_33F0, 0x4000E380, 0, 0x00009368 }, /* char/nin30/model1.dat */
                { lbl_1_rodata_563C, 0x40040FD2, 0, 0x000288D0 }, /* char/nin13/motb2.dat */
                { lbl_1_rodata_5654, 0x40028B14, 0, 0x00018898 }, /* char/nin13/motr2.dat */
                { lbl_1_rodata_566C, 0x4004970A, 0, 0x0002BF80 }, /* char/nin13/motf2.dat */
                { lbl_1_rodata_5684, 0x40027110, 0, 0x00019234 }, /* char/nin13/motp2.dat */
                { lbl_1_rodata_569C, 0x40003240, 0, 0x00001D98 }, /* char/nin13/motc2.dat */
                { lbl_1_rodata_56B4, 0x40021204, 0, 0x000126C4 }, /* char/nin13/mote2.dat */
                { lbl_1_rodata_1F80, 0x400336E0, 0, 0x0001FB54 }, /* char/nin13/moto.dat */
                { lbl_1_rodata_56CC, 0x400287E0, 0, 0x000185F8 }, /* char/nin13/motbs2.dat */
                { lbl_1_rodata_56E4, 0x40034F7C, 0, 0x000208EC }, /* char/nin13/motbt2.dat */
                { lbl_1_rodata_56FC, 0x4001C13E, 0, 0x000103B4 }, /* char/nin13/motrt2.dat */
                { lbl_1_rodata_5714, 0x4000A8D6, 0, 0x000053E4 }, /* char/nin13/motrm2.dat */
                { lbl_1_rodata_572C, 0x4002C7BC, 0, 0x00018900 }, /* char/nin13/motfm2.dat */
                { lbl_1_rodata_5744, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin13/motrtoy2.dat */
                { lbl_1_rodata_575C, 0x4000A956, 0, 0x000058FC }, /* char/nin13/motes2.dat */
                { lbl_1_rodata_5774, 0x400153CE, 0, 0x0000BDEC }, /* char/nin13/motem2.dat */
                { lbl_1_rodata_578C, 0x4000C1D4, 0, 0x00006160 }, /* char/nin13/motec2.dat */
                { lbl_1_rodata_57A4, 0x4001F8E2, 0, 0x00013EC8 }, /* char/nin13/motpm2.dat */
            },
            { /* Character 31 */
                { lbl_1_rodata_3408, 0x400195B0, 0, 0x0000F8B0 }, /* char/nin31/model0.dat */
                { lbl_1_rodata_3420, 0x4000E380, 0, 0x0000926C }, /* char/nin31/model1.dat */
                { lbl_1_rodata_563C, 0x40040FD2, 0, 0x000288D0 }, /* char/nin13/motb2.dat */
                { lbl_1_rodata_5654, 0x40028B14, 0, 0x00018898 }, /* char/nin13/motr2.dat */
                { lbl_1_rodata_566C, 0x4004970A, 0, 0x0002BF80 }, /* char/nin13/motf2.dat */
                { lbl_1_rodata_5684, 0x40027110, 0, 0x00019234 }, /* char/nin13/motp2.dat */
                { lbl_1_rodata_569C, 0x40003240, 0, 0x00001D98 }, /* char/nin13/motc2.dat */
                { lbl_1_rodata_56B4, 0x40021204, 0, 0x000126C4 }, /* char/nin13/mote2.dat */
                { lbl_1_rodata_1F80, 0x400336E0, 0, 0x0001FB54 }, /* char/nin13/moto.dat */
                { lbl_1_rodata_56CC, 0x400287E0, 0, 0x000185F8 }, /* char/nin13/motbs2.dat */
                { lbl_1_rodata_56E4, 0x40034F7C, 0, 0x000208EC }, /* char/nin13/motbt2.dat */
                { lbl_1_rodata_56FC, 0x4001C13E, 0, 0x000103B4 }, /* char/nin13/motrt2.dat */
                { lbl_1_rodata_5714, 0x4000A8D6, 0, 0x000053E4 }, /* char/nin13/motrm2.dat */
                { lbl_1_rodata_572C, 0x4002C7BC, 0, 0x00018900 }, /* char/nin13/motfm2.dat */
                { lbl_1_rodata_5744, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin13/motrtoy2.dat */
                { lbl_1_rodata_575C, 0x4000A956, 0, 0x000058FC }, /* char/nin13/motes2.dat */
                { lbl_1_rodata_5774, 0x400153CE, 0, 0x0000BDEC }, /* char/nin13/motem2.dat */
                { lbl_1_rodata_578C, 0x4000C1D4, 0, 0x00006160 }, /* char/nin13/motec2.dat */
                { lbl_1_rodata_57A4, 0x4001F8E2, 0, 0x00013EC8 }, /* char/nin13/motpm2.dat */
            },
            { /* Character 32 */
                { lbl_1_rodata_3438, 0x400195B0, 0, 0x0000F8B0 }, /* char/nin32/model0.dat */
                { lbl_1_rodata_3450, 0x4000E380, 0, 0x00009278 }, /* char/nin32/model1.dat */
                { lbl_1_rodata_563C, 0x40040FD2, 0, 0x000288D0 }, /* char/nin13/motb2.dat */
                { lbl_1_rodata_5654, 0x40028B14, 0, 0x00018898 }, /* char/nin13/motr2.dat */
                { lbl_1_rodata_566C, 0x4004970A, 0, 0x0002BF80 }, /* char/nin13/motf2.dat */
                { lbl_1_rodata_5684, 0x40027110, 0, 0x00019234 }, /* char/nin13/motp2.dat */
                { lbl_1_rodata_569C, 0x40003240, 0, 0x00001D98 }, /* char/nin13/motc2.dat */
                { lbl_1_rodata_56B4, 0x40021204, 0, 0x000126C4 }, /* char/nin13/mote2.dat */
                { lbl_1_rodata_1F80, 0x400336E0, 0, 0x0001FB54 }, /* char/nin13/moto.dat */
                { lbl_1_rodata_56CC, 0x400287E0, 0, 0x000185F8 }, /* char/nin13/motbs2.dat */
                { lbl_1_rodata_56E4, 0x40034F7C, 0, 0x000208EC }, /* char/nin13/motbt2.dat */
                { lbl_1_rodata_56FC, 0x4001C13E, 0, 0x000103B4 }, /* char/nin13/motrt2.dat */
                { lbl_1_rodata_5714, 0x4000A8D6, 0, 0x000053E4 }, /* char/nin13/motrm2.dat */
                { lbl_1_rodata_572C, 0x4002C7BC, 0, 0x00018900 }, /* char/nin13/motfm2.dat */
                { lbl_1_rodata_5744, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin13/motrtoy2.dat */
                { lbl_1_rodata_575C, 0x4000A956, 0, 0x000058FC }, /* char/nin13/motes2.dat */
                { lbl_1_rodata_5774, 0x400153CE, 0, 0x0000BDEC }, /* char/nin13/motem2.dat */
                { lbl_1_rodata_578C, 0x4000C1D4, 0, 0x00006160 }, /* char/nin13/motec2.dat */
                { lbl_1_rodata_57A4, 0x4001F8E2, 0, 0x00013EC8 }, /* char/nin13/motpm2.dat */
            },
            { /* Character 33 */
                { lbl_1_rodata_3468, 0x400150EC, 0, 0x0000DD9C }, /* char/nin33/model0.dat */
                { lbl_1_rodata_3480, 0x4000F000, 0, 0x00009BF8 }, /* char/nin33/model1.dat */
                { lbl_1_rodata_683C, 0x40049E14, 0, 0x0002EB64 }, /* char/nin33/motb2.dat */
                { lbl_1_rodata_6854, 0x40027298, 0, 0x0001892C }, /* char/nin33/motr2.dat */
                { lbl_1_rodata_686C, 0x40054A5E, 0, 0x00033308 }, /* char/nin33/motf2.dat */
                { lbl_1_rodata_6884, 0x4002A87C, 0, 0x0001B6D8 }, /* char/nin33/motp2.dat */
                { lbl_1_rodata_689C, 0x40002DC4, 0, 0x00001B18 }, /* char/nin33/motc2.dat */
                { lbl_1_rodata_68B4, 0x40023C14, 0, 0x00015948 }, /* char/nin33/mote2.dat */
                { lbl_1_rodata_3510, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin33/moto.dat */
                { lbl_1_rodata_68CC, 0x4002DC16, 0, 0x0001BB68 }, /* char/nin33/motbs2.dat */
                { lbl_1_rodata_68E4, 0x4003BDA4, 0, 0x0002535C }, /* char/nin33/motbt2.dat */
                { lbl_1_rodata_68FC, 0x4001D84C, 0, 0x00011AE4 }, /* char/nin33/motrt2.dat */
                { lbl_1_rodata_6914, 0x4000E09A, 0, 0x00007BB0 }, /* char/nin33/motrm2.dat */
                { lbl_1_rodata_692C, 0x40031D66, 0, 0x0001C7FC }, /* char/nin33/motfm2.dat */
                { lbl_1_rodata_6944, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin33/motrtoy2.dat */
                { lbl_1_rodata_695C, 0x4000B4A4, 0, 0x000064C4 }, /* char/nin33/motes2.dat */
                { lbl_1_rodata_6974, 0x40018C14, 0, 0x0000F6E0 }, /* char/nin33/motem2.dat */
                { lbl_1_rodata_698C, 0x4000B88E, 0, 0x00005B3C }, /* char/nin33/motec2.dat */
                { lbl_1_rodata_69A4, 0x40022658, 0, 0x00015F24 }, /* char/nin33/motpm2.dat */
            },
            { /* Character 34 */
                { lbl_1_rodata_3614, 0x400150EC, 0, 0x0000DD6C }, /* char/nin34/model0.dat */
                { lbl_1_rodata_362C, 0x4000F000, 0, 0x00009BCC }, /* char/nin34/model1.dat */
                { lbl_1_rodata_683C, 0x40049E14, 0, 0x0002EB64 }, /* char/nin33/motb2.dat */
                { lbl_1_rodata_6854, 0x40027298, 0, 0x0001892C }, /* char/nin33/motr2.dat */
                { lbl_1_rodata_686C, 0x40054A5E, 0, 0x00033308 }, /* char/nin33/motf2.dat */
                { lbl_1_rodata_6884, 0x4002A87C, 0, 0x0001B6D8 }, /* char/nin33/motp2.dat */
                { lbl_1_rodata_689C, 0x40002DC4, 0, 0x00001B18 }, /* char/nin33/motc2.dat */
                { lbl_1_rodata_68B4, 0x40023C14, 0, 0x00015948 }, /* char/nin33/mote2.dat */
                { lbl_1_rodata_3510, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin33/moto.dat */
                { lbl_1_rodata_68CC, 0x4002DC16, 0, 0x0001BB68 }, /* char/nin33/motbs2.dat */
                { lbl_1_rodata_68E4, 0x4003BDA4, 0, 0x0002535C }, /* char/nin33/motbt2.dat */
                { lbl_1_rodata_68FC, 0x4001D84C, 0, 0x00011AE4 }, /* char/nin33/motrt2.dat */
                { lbl_1_rodata_6914, 0x4000E09A, 0, 0x00007BB0 }, /* char/nin33/motrm2.dat */
                { lbl_1_rodata_692C, 0x40031D66, 0, 0x0001C7FC }, /* char/nin33/motfm2.dat */
                { lbl_1_rodata_6944, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin33/motrtoy2.dat */
                { lbl_1_rodata_695C, 0x4000B4A4, 0, 0x000064C4 }, /* char/nin33/motes2.dat */
                { lbl_1_rodata_6974, 0x40018C14, 0, 0x0000F6E0 }, /* char/nin33/motem2.dat */
                { lbl_1_rodata_698C, 0x4000B88E, 0, 0x00005B3C }, /* char/nin33/motec2.dat */
                { lbl_1_rodata_69A4, 0x40022658, 0, 0x00015F24 }, /* char/nin33/motpm2.dat */
            },
            { /* Character 35 */
                { lbl_1_rodata_3644, 0x400150EC, 0, 0x0000DD50 }, /* char/nin35/model0.dat */
                { lbl_1_rodata_365C, 0x4000F000, 0, 0x00009BAC }, /* char/nin35/model1.dat */
                { lbl_1_rodata_683C, 0x40049E14, 0, 0x0002EB64 }, /* char/nin33/motb2.dat */
                { lbl_1_rodata_6854, 0x40027298, 0, 0x0001892C }, /* char/nin33/motr2.dat */
                { lbl_1_rodata_686C, 0x40054A5E, 0, 0x00033308 }, /* char/nin33/motf2.dat */
                { lbl_1_rodata_6884, 0x4002A87C, 0, 0x0001B6D8 }, /* char/nin33/motp2.dat */
                { lbl_1_rodata_689C, 0x40002DC4, 0, 0x00001B18 }, /* char/nin33/motc2.dat */
                { lbl_1_rodata_68B4, 0x40023C14, 0, 0x00015948 }, /* char/nin33/mote2.dat */
                { lbl_1_rodata_3510, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin33/moto.dat */
                { lbl_1_rodata_68CC, 0x4002DC16, 0, 0x0001BB68 }, /* char/nin33/motbs2.dat */
                { lbl_1_rodata_68E4, 0x4003BDA4, 0, 0x0002535C }, /* char/nin33/motbt2.dat */
                { lbl_1_rodata_68FC, 0x4001D84C, 0, 0x00011AE4 }, /* char/nin33/motrt2.dat */
                { lbl_1_rodata_6914, 0x4000E09A, 0, 0x00007BB0 }, /* char/nin33/motrm2.dat */
                { lbl_1_rodata_692C, 0x40031D66, 0, 0x0001C7FC }, /* char/nin33/motfm2.dat */
                { lbl_1_rodata_6944, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin33/motrtoy2.dat */
                { lbl_1_rodata_695C, 0x4000B4A4, 0, 0x000064C4 }, /* char/nin33/motes2.dat */
                { lbl_1_rodata_6974, 0x40018C14, 0, 0x0000F6E0 }, /* char/nin33/motem2.dat */
                { lbl_1_rodata_698C, 0x4000B88E, 0, 0x00005B3C }, /* char/nin33/motec2.dat */
                { lbl_1_rodata_69A4, 0x40022658, 0, 0x00015F24 }, /* char/nin33/motpm2.dat */
            },
            { /* Character 36 */
                { lbl_1_rodata_3674, 0x400150EC, 0, 0x0000DE80 }, /* char/nin36/model0.dat */
                { lbl_1_rodata_368C, 0x4000F000, 0, 0x00009CDC }, /* char/nin36/model1.dat */
                { lbl_1_rodata_683C, 0x40049E14, 0, 0x0002EB64 }, /* char/nin33/motb2.dat */
                { lbl_1_rodata_6854, 0x40027298, 0, 0x0001892C }, /* char/nin33/motr2.dat */
                { lbl_1_rodata_686C, 0x40054A5E, 0, 0x00033308 }, /* char/nin33/motf2.dat */
                { lbl_1_rodata_6884, 0x4002A87C, 0, 0x0001B6D8 }, /* char/nin33/motp2.dat */
                { lbl_1_rodata_689C, 0x40002DC4, 0, 0x00001B18 }, /* char/nin33/motc2.dat */
                { lbl_1_rodata_68B4, 0x40023C14, 0, 0x00015948 }, /* char/nin33/mote2.dat */
                { lbl_1_rodata_3510, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin33/moto.dat */
                { lbl_1_rodata_68CC, 0x4002DC16, 0, 0x0001BB68 }, /* char/nin33/motbs2.dat */
                { lbl_1_rodata_68E4, 0x4003BDA4, 0, 0x0002535C }, /* char/nin33/motbt2.dat */
                { lbl_1_rodata_68FC, 0x4001D84C, 0, 0x00011AE4 }, /* char/nin33/motrt2.dat */
                { lbl_1_rodata_6914, 0x4000E09A, 0, 0x00007BB0 }, /* char/nin33/motrm2.dat */
                { lbl_1_rodata_692C, 0x40031D66, 0, 0x0001C7FC }, /* char/nin33/motfm2.dat */
                { lbl_1_rodata_6944, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin33/motrtoy2.dat */
                { lbl_1_rodata_695C, 0x4000B4A4, 0, 0x000064C4 }, /* char/nin33/motes2.dat */
                { lbl_1_rodata_6974, 0x40018C14, 0, 0x0000F6E0 }, /* char/nin33/motem2.dat */
                { lbl_1_rodata_698C, 0x4000B88E, 0, 0x00005B3C }, /* char/nin33/motec2.dat */
                { lbl_1_rodata_69A4, 0x40022658, 0, 0x00015F24 }, /* char/nin33/motpm2.dat */
            },
            { /* Character 37 */
                { lbl_1_rodata_36A4, 0x40017300, 0, 0x0000F260 }, /* char/nin37/model0.dat */
                { lbl_1_rodata_36BC, 0x40011D40, 0, 0x0000AED0 }, /* char/nin37/model1.dat */
                { lbl_1_rodata_69BC, 0x4002D4D6, 0, 0x0001C5A4 }, /* char/nin37/motb2.dat */
                { lbl_1_rodata_69D4, 0x40015DEE, 0, 0x0000CFE0 }, /* char/nin37/motr2.dat */
                { lbl_1_rodata_69EC, 0x4002DB4C, 0, 0x00018E78 }, /* char/nin37/motf2.dat */
                { lbl_1_rodata_6A04, 0x40019FE2, 0, 0x00010C58 }, /* char/nin37/motp2.dat */
                { lbl_1_rodata_6A1C, 0x40003542, 0, 0x00002188 }, /* char/nin37/motc2.dat */
                { lbl_1_rodata_6A34, 0x400108C2, 0, 0x00009730 }, /* char/nin37/mote2.dat */
                { lbl_1_rodata_374C, 0x4009C9B8, 0, 0x0005C2D0 }, /* char/nin37/moto.dat */
                { lbl_1_rodata_6A4C, 0x4001E53A, 0, 0x000116C8 }, /* char/nin37/motbs2.dat */
                { lbl_1_rodata_6A64, 0x4002241E, 0, 0x000147A4 }, /* char/nin37/motbt2.dat */
                { lbl_1_rodata_6A7C, 0x40010B90, 0, 0x000092D8 }, /* char/nin37/motrt2.dat */
                { lbl_1_rodata_6A94, 0x40008F30, 0, 0x0000453C }, /* char/nin37/motrm2.dat */
                { lbl_1_rodata_6AAC, 0x4001D1D0, 0, 0x0000EAF8 }, /* char/nin37/motfm2.dat */
                { lbl_1_rodata_6AC4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin37/motrtoy2.dat */
                { lbl_1_rodata_6ADC, 0x40007FCC, 0, 0x00003DD4 }, /* char/nin37/motes2.dat */
                { lbl_1_rodata_6AF4, 0x4000F10A, 0, 0x000088EC }, /* char/nin37/motem2.dat */
                { lbl_1_rodata_6B0C, 0x40004D48, 0, 0x00001A78 }, /* char/nin37/motec2.dat */
                { lbl_1_rodata_6B24, 0x400188F6, 0, 0x0000FBD8 }, /* char/nin37/motpm2.dat */
            },
            { /* Character 38 */
                { lbl_1_rodata_3850, 0x400196C0, 0, 0x000126C0 }, /* char/nin38/model0.dat */
                { lbl_1_rodata_3868, 0x40010B60, 0, 0x0000B3F4 }, /* char/nin38/model1.dat */
                { lbl_1_rodata_6B3C, 0x4005DC16, 0, 0x00038DAC }, /* char/nin38/motb2.dat */
                { lbl_1_rodata_6B54, 0x40034C00, 0, 0x0001E9A4 }, /* char/nin38/motr2.dat */
                { lbl_1_rodata_6B6C, 0x4005E28A, 0, 0x00034A04 }, /* char/nin38/motf2.dat */
                { lbl_1_rodata_6B84, 0x4003DFD2, 0, 0x00025B94 }, /* char/nin38/motp2.dat */
                { lbl_1_rodata_6B9C, 0x40002920, 0, 0x000015AC }, /* char/nin38/motc2.dat */
                { lbl_1_rodata_6BB4, 0x4002B206, 0, 0x00018DDC }, /* char/nin38/mote2.dat */
                { lbl_1_rodata_38F8, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin38/moto.dat */
                { lbl_1_rodata_6BCC, 0x4003AFA0, 0, 0x00022830 }, /* char/nin38/motbs2.dat */
                { lbl_1_rodata_6BE4, 0x4004973E, 0, 0x0002BE60 }, /* char/nin38/motbt2.dat */
                { lbl_1_rodata_6BFC, 0x40026E14, 0, 0x00016560 }, /* char/nin38/motrt2.dat */
                { lbl_1_rodata_6C14, 0x4000CAC8, 0, 0x000066B4 }, /* char/nin38/motrm2.dat */
                { lbl_1_rodata_6C2C, 0x4003594A, 0, 0x0001C83C }, /* char/nin38/motfm2.dat */
                { lbl_1_rodata_6C44, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin38/motrtoy2.dat */
                { lbl_1_rodata_6C5C, 0x4000DD92, 0, 0x00007374 }, /* char/nin38/motes2.dat */
                { lbl_1_rodata_6C74, 0x4001D630, 0, 0x000111C0 }, /* char/nin38/motem2.dat */
                { lbl_1_rodata_6C8C, 0x4000C4E0, 0, 0x00005BBC }, /* char/nin38/motec2.dat */
                { lbl_1_rodata_6CA4, 0x40030736, 0, 0x0001CAEC }, /* char/nin38/motpm2.dat */
            },
            { /* Character 39 */
                { lbl_1_rodata_39FC, 0x4001F27C, 0, 0x000154D0 }, /* char/nin39/model0.dat */
                { lbl_1_rodata_3A14, 0x40012B00, 0, 0x0000C0A4 }, /* char/nin39/model1.dat */
                { lbl_1_rodata_6CBC, 0x4005DE26, 0, 0x0003CDD8 }, /* char/nin39/motb2.dat */
                { lbl_1_rodata_6CD4, 0x4002C266, 0, 0x0001B364 }, /* char/nin39/motr2.dat */
                { lbl_1_rodata_6CEC, 0x40063F5E, 0, 0x0003CA20 }, /* char/nin39/motf2.dat */
                { lbl_1_rodata_6D04, 0x4003797E, 0, 0x0002449C }, /* char/nin39/motp2.dat */
                { lbl_1_rodata_6D1C, 0x40004BAC, 0, 0x00002FE0 }, /* char/nin39/motc2.dat */
                { lbl_1_rodata_6D34, 0x4002A402, 0, 0x00019B20 }, /* char/nin39/mote2.dat */
                { lbl_1_rodata_3AA4, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin39/moto.dat */
                { lbl_1_rodata_6D4C, 0x4003A81A, 0, 0x00024E1C }, /* char/nin39/motbs2.dat */
                { lbl_1_rodata_6D64, 0x4004C49A, 0, 0x00030B2C }, /* char/nin39/motbt2.dat */
                { lbl_1_rodata_6D7C, 0x4001FD10, 0, 0x00012AC0 }, /* char/nin39/motrt2.dat */
                { lbl_1_rodata_6D94, 0x4000ECCE, 0, 0x000080A8 }, /* char/nin39/motrm2.dat */
                { lbl_1_rodata_6DAC, 0x400358B2, 0, 0x0001E9D4 }, /* char/nin39/motfm2.dat */
                { lbl_1_rodata_6DC4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin39/motrtoy2.dat */
                { lbl_1_rodata_6DDC, 0x4000D5B0, 0, 0x00007A18 }, /* char/nin39/motes2.dat */
                { lbl_1_rodata_6DF4, 0x4002085C, 0, 0x000143AC }, /* char/nin39/motem2.dat */
                { lbl_1_rodata_6E0C, 0x400093AE, 0, 0x0000474C }, /* char/nin39/motec2.dat */
                { lbl_1_rodata_6E24, 0x4002CE76, 0, 0x0001D144 }, /* char/nin39/motpm2.dat */
            },
            { /* Character 40 */
                { lbl_1_rodata_3BA8, 0x400118C8, 0, 0x0000D7B8 }, /* char/nin40/model0.dat */
                { lbl_1_rodata_3BC0, 0x40007C20, 0, 0x000052E8 }, /* char/nin40/model1.dat */
                { lbl_1_rodata_6E3C, 0x40041B10, 0, 0x00028878 }, /* char/nin40/motb2.dat */
                { lbl_1_rodata_6E54, 0x4001D6F4, 0, 0x00011378 }, /* char/nin40/motr2.dat */
                { lbl_1_rodata_6E6C, 0x40047664, 0, 0x0002A50C }, /* char/nin40/motf2.dat */
                { lbl_1_rodata_6E84, 0x40021F52, 0, 0x000156BC }, /* char/nin40/motp2.dat */
                { lbl_1_rodata_6E9C, 0x400030E2, 0, 0x00001C34 }, /* char/nin40/motc2.dat */
                { lbl_1_rodata_6EB4, 0x4001F04E, 0, 0x00010888 }, /* char/nin40/mote2.dat */
                { lbl_1_rodata_3C50, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin40/moto.dat */
                { lbl_1_rodata_6ECC, 0x400296AC, 0, 0x00018924 }, /* char/nin40/motbs2.dat */
                { lbl_1_rodata_6EE4, 0x400347F4, 0, 0x0001FD6C }, /* char/nin40/motbt2.dat */
                { lbl_1_rodata_6EFC, 0x40016ED4, 0, 0x0000D008 }, /* char/nin40/motrt2.dat */
                { lbl_1_rodata_6F14, 0x4000AA58, 0, 0x00005630 }, /* char/nin40/motrm2.dat */
                { lbl_1_rodata_6F2C, 0x4002F530, 0, 0x0001A5B8 }, /* char/nin40/motfm2.dat */
                { lbl_1_rodata_6F44, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin40/motrtoy2.dat */
                { lbl_1_rodata_6F5C, 0x4000AA9C, 0, 0x00005AE0 }, /* char/nin40/motes2.dat */
                { lbl_1_rodata_6F74, 0x40014292, 0, 0x0000AD54 }, /* char/nin40/motem2.dat */
                { lbl_1_rodata_6F8C, 0x4000B870, 0, 0x00005714 }, /* char/nin40/motec2.dat */
                { lbl_1_rodata_6FA4, 0x4001AE56, 0, 0x00010988 }, /* char/nin40/motpm2.dat */
            },
            { /* Character 41 */
                { lbl_1_rodata_3D54, 0x40018028, 0, 0x00012FD0 }, /* char/nin41/model0.dat */
                { lbl_1_rodata_3D6C, 0x4000A1E0, 0, 0x00006CCC }, /* char/nin41/model1.dat */
                { lbl_1_rodata_6FBC, 0x4004F4A8, 0, 0x0002FAF4 }, /* char/nin41/motb2.dat */
                { lbl_1_rodata_6FD4, 0x4002BCF0, 0, 0x000192D4 }, /* char/nin41/motr2.dat */
                { lbl_1_rodata_6FEC, 0x40059A24, 0, 0x0003356C }, /* char/nin41/motf2.dat */
                { lbl_1_rodata_7004, 0x4002CCBE, 0, 0x0001AE14 }, /* char/nin41/motp2.dat */
                { lbl_1_rodata_701C, 0x40004272, 0, 0x00002470 }, /* char/nin41/motc2.dat */
                { lbl_1_rodata_7034, 0x4002BD44, 0, 0x00017730 }, /* char/nin41/mote2.dat */
                { lbl_1_rodata_3DFC, 0x4009C7A8, 0, 0x0005C1DC }, /* char/nin41/moto.dat */
                { lbl_1_rodata_704C, 0x4002FBC0, 0, 0x0001B5F0 }, /* char/nin41/motbs2.dat */
                { lbl_1_rodata_7064, 0x40040DCE, 0, 0x000269B0 }, /* char/nin41/motbt2.dat */
                { lbl_1_rodata_707C, 0x40020A8A, 0, 0x000123B4 }, /* char/nin41/motrt2.dat */
                { lbl_1_rodata_7094, 0x4000D5C8, 0, 0x00007070 }, /* char/nin41/motrm2.dat */
                { lbl_1_rodata_70AC, 0x4003A152, 0, 0x00020228 }, /* char/nin41/motfm2.dat */
                { lbl_1_rodata_70C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin41/motrtoy2.dat */
                { lbl_1_rodata_70DC, 0x4000E134, 0, 0x00007100 }, /* char/nin41/motes2.dat */
                { lbl_1_rodata_70F4, 0x4001EFB4, 0, 0x00010D88 }, /* char/nin41/motem2.dat */
                { lbl_1_rodata_710C, 0x4000D24C, 0, 0x00006478 }, /* char/nin41/motec2.dat */
                { lbl_1_rodata_7124, 0x4002656A, 0, 0x00017164 }, /* char/nin41/motpm2.dat */
            },
            { /* Character 42 */
                { lbl_1_rodata_3F00, 0x40020FDC, 0, 0x00017934 }, /* char/nin42/model0.dat */
                { lbl_1_rodata_3F18, 0x4000DFC0, 0, 0x0000A1F4 }, /* char/nin42/model1.dat */
                { lbl_1_rodata_54BC, 0x40049138, 0, 0x0002F164 }, /* char/nin12/motb2.dat */
                { lbl_1_rodata_54D4, 0x40031382, 0, 0x0001F8DC }, /* char/nin12/motr2.dat */
                { lbl_1_rodata_54EC, 0x4005105A, 0, 0x00030DEC }, /* char/nin12/motf2.dat */
                { lbl_1_rodata_5504, 0x4002C1C6, 0, 0x0001CC24 }, /* char/nin12/motp2.dat */
                { lbl_1_rodata_551C, 0x40002E32, 0, 0x00001974 }, /* char/nin12/motc2.dat */
                { lbl_1_rodata_5534, 0x4001E428, 0, 0x00010C08 }, /* char/nin12/mote2.dat */
                { lbl_1_rodata_1DD4, 0x400336E0, 0, 0x0001FB54 }, /* char/nin12/moto.dat */
                { lbl_1_rodata_554C, 0x4002E522, 0, 0x0001CD78 }, /* char/nin12/motbs2.dat */
                { lbl_1_rodata_5564, 0x40034EF2, 0, 0x00021214 }, /* char/nin12/motbt2.dat */
                { lbl_1_rodata_557C, 0x40028D72, 0, 0x0001A2BC }, /* char/nin12/motrt2.dat */
                { lbl_1_rodata_5594, 0x40010670, 0, 0x000094DC }, /* char/nin12/motrm2.dat */
                { lbl_1_rodata_55AC, 0x4002E65C, 0, 0x0001A2F0 }, /* char/nin12/motfm2.dat */
                { lbl_1_rodata_55C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin12/motrtoy2.dat */
                { lbl_1_rodata_55DC, 0x400094FC, 0, 0x00004898 }, /* char/nin12/motes2.dat */
                { lbl_1_rodata_55F4, 0x4001327A, 0, 0x0000AE18 }, /* char/nin12/motem2.dat */
                { lbl_1_rodata_560C, 0x4000C15C, 0, 0x00005F60 }, /* char/nin12/motec2.dat */
                { lbl_1_rodata_5624, 0x40026034, 0, 0x00018D34 }, /* char/nin12/motpm2.dat */
            },
            { /* Character 43 */
                { lbl_1_rodata_3F30, 0x40022D3C, 0, 0x000191A4 }, /* char/nin43/model0.dat */
                { lbl_1_rodata_3F48, 0x4000FD40, 0, 0x0000B958 }, /* char/nin43/model1.dat */
                { lbl_1_rodata_60BC, 0x4003B996, 0, 0x00025900 }, /* char/nin20/motb2.dat */
                { lbl_1_rodata_60D4, 0x400229E2, 0, 0x000147AC }, /* char/nin20/motr2.dat */
                { lbl_1_rodata_60EC, 0x4003FFC8, 0, 0x000257DC }, /* char/nin20/motf2.dat */
                { lbl_1_rodata_6104, 0x4002C386, 0, 0x0001C328 }, /* char/nin20/motp2.dat */
                { lbl_1_rodata_611C, 0x40002F9A, 0, 0x00001A28 }, /* char/nin20/motc2.dat */
                { lbl_1_rodata_6134, 0x400182F0, 0, 0x0000CC9C }, /* char/nin20/mote2.dat */
                { lbl_1_rodata_2B34, 0x400336E0, 0, 0x0001FB54 }, /* char/nin20/moto.dat */
                { lbl_1_rodata_614C, 0x400213EE, 0, 0x00013540 }, /* char/nin20/motbs2.dat */
                { lbl_1_rodata_6164, 0x40031ECA, 0, 0x0001F04C }, /* char/nin20/motbt2.dat */
                { lbl_1_rodata_617C, 0x40018A28, 0, 0x0000E00C }, /* char/nin20/motrt2.dat */
                { lbl_1_rodata_6194, 0x4000BDEA, 0, 0x000061F8 }, /* char/nin20/motrm2.dat */
                { lbl_1_rodata_61AC, 0x40024616, 0, 0x000130CC }, /* char/nin20/motfm2.dat */
                { lbl_1_rodata_61C4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin20/motrtoy2.dat */
                { lbl_1_rodata_61DC, 0x40007B86, 0, 0x000039A8 }, /* char/nin20/motes2.dat */
                { lbl_1_rodata_61F4, 0x4000F814, 0, 0x0000831C }, /* char/nin20/motem2.dat */
                { lbl_1_rodata_620C, 0x4000A68C, 0, 0x00004D44 }, /* char/nin20/motec2.dat */
                { lbl_1_rodata_6224, 0x400246A6, 0, 0x00017314 }, /* char/nin20/motpm2.dat */
            },
            { /* Character 44 */
                { lbl_1_rodata_3F60, 0x40016320, 0, 0x0000E1BC }, /* char/nin44/model0.dat */
                { lbl_1_rodata_3F78, 0x40012C40, 0, 0x0000B6F0 }, /* char/nin44/model1.dat */
                { lbl_1_rodata_5ABC, 0x400458E4, 0, 0x0002A024 }, /* char/nin16/motb2.dat */
                { lbl_1_rodata_5AD4, 0x40020E66, 0, 0x00012FA0 }, /* char/nin16/motr2.dat */
                { lbl_1_rodata_5AEC, 0x4004D5C8, 0, 0x0002C2FC }, /* char/nin16/motf2.dat */
                { lbl_1_rodata_5B04, 0x40027776, 0, 0x000171A4 }, /* char/nin16/motp2.dat */
                { lbl_1_rodata_5B1C, 0x400032EC, 0, 0x00001EDC }, /* char/nin16/motc2.dat */
                { lbl_1_rodata_5B34, 0x4001F090, 0, 0x000107BC }, /* char/nin16/mote2.dat */
                { lbl_1_rodata_2484, 0x400336E0, 0, 0x0001FB54 }, /* char/nin16/moto.dat */
                { lbl_1_rodata_5B4C, 0x4002A278, 0, 0x000180AC }, /* char/nin16/motbs2.dat */
                { lbl_1_rodata_5B64, 0x400360EE, 0, 0x0002033C }, /* char/nin16/motbt2.dat */
                { lbl_1_rodata_5B7C, 0x4001768C, 0, 0x0000D18C }, /* char/nin16/motrt2.dat */
                { lbl_1_rodata_5B94, 0x4000BB46, 0, 0x00005F20 }, /* char/nin16/motrm2.dat */
                { lbl_1_rodata_5BAC, 0x4002C576, 0, 0x00017A08 }, /* char/nin16/motfm2.dat */
                { lbl_1_rodata_5BC4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin16/motrtoy2.dat */
                { lbl_1_rodata_5BDC, 0x4000A4DC, 0, 0x00005138 }, /* char/nin16/motes2.dat */
                { lbl_1_rodata_5BF4, 0x4001464C, 0, 0x0000B2AC }, /* char/nin16/motem2.dat */
                { lbl_1_rodata_5C0C, 0x4000A8BE, 0, 0x00004E84 }, /* char/nin16/motec2.dat */
                { lbl_1_rodata_5C24, 0x40020A94, 0, 0x000128C4 }, /* char/nin16/motpm2.dat */
            },
            { /* Character 45 */
                { lbl_1_rodata_3F90, 0x40016320, 0, 0x0000E198 }, /* char/nin45/model0.dat */
                { lbl_1_rodata_3FA8, 0x40012C40, 0, 0x0000B6CC }, /* char/nin45/model1.dat */
                { lbl_1_rodata_5ABC, 0x400458E4, 0, 0x0002A024 }, /* char/nin16/motb2.dat */
                { lbl_1_rodata_5AD4, 0x40020E66, 0, 0x00012FA0 }, /* char/nin16/motr2.dat */
                { lbl_1_rodata_5AEC, 0x4004D5C8, 0, 0x0002C2FC }, /* char/nin16/motf2.dat */
                { lbl_1_rodata_5B04, 0x40027776, 0, 0x000171A4 }, /* char/nin16/motp2.dat */
                { lbl_1_rodata_5B1C, 0x400032EC, 0, 0x00001EDC }, /* char/nin16/motc2.dat */
                { lbl_1_rodata_5B34, 0x4001F090, 0, 0x000107BC }, /* char/nin16/mote2.dat */
                { lbl_1_rodata_2484, 0x400336E0, 0, 0x0001FB54 }, /* char/nin16/moto.dat */
                { lbl_1_rodata_5B4C, 0x4002A278, 0, 0x000180AC }, /* char/nin16/motbs2.dat */
                { lbl_1_rodata_5B64, 0x400360EE, 0, 0x0002033C }, /* char/nin16/motbt2.dat */
                { lbl_1_rodata_5B7C, 0x4001768C, 0, 0x0000D18C }, /* char/nin16/motrt2.dat */
                { lbl_1_rodata_5B94, 0x4000BB46, 0, 0x00005F20 }, /* char/nin16/motrm2.dat */
                { lbl_1_rodata_5BAC, 0x4002C576, 0, 0x00017A08 }, /* char/nin16/motfm2.dat */
                { lbl_1_rodata_5BC4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin16/motrtoy2.dat */
                { lbl_1_rodata_5BDC, 0x4000A4DC, 0, 0x00005138 }, /* char/nin16/motes2.dat */
                { lbl_1_rodata_5BF4, 0x4001464C, 0, 0x0000B2AC }, /* char/nin16/motem2.dat */
                { lbl_1_rodata_5C0C, 0x4000A8BE, 0, 0x00004E84 }, /* char/nin16/motec2.dat */
                { lbl_1_rodata_5C24, 0x40020A94, 0, 0x000128C4 }, /* char/nin16/motpm2.dat */
            },
            { /* Character 46 */
                { lbl_1_rodata_3FC0, 0x40016320, 0, 0x0000E1C4 }, /* char/nin46/model0.dat */
                { lbl_1_rodata_3FD8, 0x40012C40, 0, 0x0000B6F8 }, /* char/nin46/model1.dat */
                { lbl_1_rodata_5ABC, 0x400458E4, 0, 0x0002A024 }, /* char/nin16/motb2.dat */
                { lbl_1_rodata_5AD4, 0x40020E66, 0, 0x00012FA0 }, /* char/nin16/motr2.dat */
                { lbl_1_rodata_5AEC, 0x4004D5C8, 0, 0x0002C2FC }, /* char/nin16/motf2.dat */
                { lbl_1_rodata_5B04, 0x40027776, 0, 0x000171A4 }, /* char/nin16/motp2.dat */
                { lbl_1_rodata_5B1C, 0x400032EC, 0, 0x00001EDC }, /* char/nin16/motc2.dat */
                { lbl_1_rodata_5B34, 0x4001F090, 0, 0x000107BC }, /* char/nin16/mote2.dat */
                { lbl_1_rodata_2484, 0x400336E0, 0, 0x0001FB54 }, /* char/nin16/moto.dat */
                { lbl_1_rodata_5B4C, 0x4002A278, 0, 0x000180AC }, /* char/nin16/motbs2.dat */
                { lbl_1_rodata_5B64, 0x400360EE, 0, 0x0002033C }, /* char/nin16/motbt2.dat */
                { lbl_1_rodata_5B7C, 0x4001768C, 0, 0x0000D18C }, /* char/nin16/motrt2.dat */
                { lbl_1_rodata_5B94, 0x4000BB46, 0, 0x00005F20 }, /* char/nin16/motrm2.dat */
                { lbl_1_rodata_5BAC, 0x4002C576, 0, 0x00017A08 }, /* char/nin16/motfm2.dat */
                { lbl_1_rodata_5BC4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin16/motrtoy2.dat */
                { lbl_1_rodata_5BDC, 0x4000A4DC, 0, 0x00005138 }, /* char/nin16/motes2.dat */
                { lbl_1_rodata_5BF4, 0x4001464C, 0, 0x0000B2AC }, /* char/nin16/motem2.dat */
                { lbl_1_rodata_5C0C, 0x4000A8BE, 0, 0x00004E84 }, /* char/nin16/motec2.dat */
                { lbl_1_rodata_5C24, 0x40020A94, 0, 0x000128C4 }, /* char/nin16/motpm2.dat */
            },
            { /* Character 47 */
                { lbl_1_rodata_3FF0, 0x40016320, 0, 0x0000E0FC }, /* char/nin47/model0.dat */
                { lbl_1_rodata_4008, 0x40012C40, 0, 0x0000B630 }, /* char/nin47/model1.dat */
                { lbl_1_rodata_5ABC, 0x400458E4, 0, 0x0002A024 }, /* char/nin16/motb2.dat */
                { lbl_1_rodata_5AD4, 0x40020E66, 0, 0x00012FA0 }, /* char/nin16/motr2.dat */
                { lbl_1_rodata_5AEC, 0x4004D5C8, 0, 0x0002C2FC }, /* char/nin16/motf2.dat */
                { lbl_1_rodata_5B04, 0x40027776, 0, 0x000171A4 }, /* char/nin16/motp2.dat */
                { lbl_1_rodata_5B1C, 0x400032EC, 0, 0x00001EDC }, /* char/nin16/motc2.dat */
                { lbl_1_rodata_5B34, 0x4001F090, 0, 0x000107BC }, /* char/nin16/mote2.dat */
                { lbl_1_rodata_2484, 0x400336E0, 0, 0x0001FB54 }, /* char/nin16/moto.dat */
                { lbl_1_rodata_5B4C, 0x4002A278, 0, 0x000180AC }, /* char/nin16/motbs2.dat */
                { lbl_1_rodata_5B64, 0x400360EE, 0, 0x0002033C }, /* char/nin16/motbt2.dat */
                { lbl_1_rodata_5B7C, 0x4001768C, 0, 0x0000D18C }, /* char/nin16/motrt2.dat */
                { lbl_1_rodata_5B94, 0x4000BB46, 0, 0x00005F20 }, /* char/nin16/motrm2.dat */
                { lbl_1_rodata_5BAC, 0x4002C576, 0, 0x00017A08 }, /* char/nin16/motfm2.dat */
                { lbl_1_rodata_5BC4, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin16/motrtoy2.dat */
                { lbl_1_rodata_5BDC, 0x4000A4DC, 0, 0x00005138 }, /* char/nin16/motes2.dat */
                { lbl_1_rodata_5BF4, 0x4001464C, 0, 0x0000B2AC }, /* char/nin16/motem2.dat */
                { lbl_1_rodata_5C0C, 0x4000A8BE, 0, 0x00004E84 }, /* char/nin16/motec2.dat */
                { lbl_1_rodata_5C24, 0x40020A94, 0, 0x000128C4 }, /* char/nin16/motpm2.dat */
            },
            { /* Character 48 */
                { lbl_1_rodata_4020, 0x40012910, 0, 0x0000CF04 }, /* char/nin48/model0.dat */
                { lbl_1_rodata_4038, 0x4000D4C0, 0, 0x000089BC }, /* char/nin48/model1.dat */
                { lbl_1_rodata_713C, 0x4004692A, 0, 0x0002BDA0 }, /* char/nin48/motb2.dat */
                { lbl_1_rodata_7154, 0x40022760, 0, 0x00014394 }, /* char/nin48/motr2.dat */
                { lbl_1_rodata_716C, 0x40058C62, 0, 0x00035348 }, /* char/nin48/motf2.dat */
                { lbl_1_rodata_7184, 0x4002A978, 0, 0x0001AF6C }, /* char/nin48/motp2.dat */
                { lbl_1_rodata_719C, 0x40002E50, 0, 0x00001A40 }, /* char/nin48/motc2.dat */
                { lbl_1_rodata_71B4, 0x400219D2, 0, 0x00012A88 }, /* char/nin48/mote2.dat */
                { lbl_1_rodata_40C8, 0x4004E820, 0, 0x0002E358 }, /* char/nin48/moto.dat */
                { lbl_1_rodata_71CC, 0x4002CEBA, 0, 0x0001AC10 }, /* char/nin48/motbs2.dat */
                { lbl_1_rodata_71E4, 0x4003BFE6, 0, 0x00024E48 }, /* char/nin48/motbt2.dat */
                { lbl_1_rodata_71FC, 0x4001A25C, 0, 0x0000EC58 }, /* char/nin48/motrt2.dat */
                { lbl_1_rodata_7214, 0x4000BEC4, 0, 0x0000616C }, /* char/nin48/motrm2.dat */
                { lbl_1_rodata_722C, 0x40033CDA, 0, 0x0001D2AC }, /* char/nin48/motfm2.dat */
                { lbl_1_rodata_7244, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin48/motrtoy2.dat */
                { lbl_1_rodata_725C, 0x4000B02E, 0, 0x00005BDC }, /* char/nin48/motes2.dat */
                { lbl_1_rodata_7274, 0x400168E2, 0, 0x0000CD08 }, /* char/nin48/motem2.dat */
                { lbl_1_rodata_728C, 0x4000C4EC, 0, 0x00005E34 }, /* char/nin48/motec2.dat */
                { lbl_1_rodata_72A4, 0x4002346C, 0, 0x00016348 }, /* char/nin48/motpm2.dat */
            },
            { /* Character 49 */
                { lbl_1_rodata_41CC, 0x40012910, 0, 0x0000CEDC }, /* char/nin49/model0.dat */
                { lbl_1_rodata_41E4, 0x4000D4C0, 0, 0x00008994 }, /* char/nin49/model1.dat */
                { lbl_1_rodata_713C, 0x4004692A, 0, 0x0002BDA0 }, /* char/nin48/motb2.dat */
                { lbl_1_rodata_7154, 0x40022760, 0, 0x00014394 }, /* char/nin48/motr2.dat */
                { lbl_1_rodata_716C, 0x40058C62, 0, 0x00035348 }, /* char/nin48/motf2.dat */
                { lbl_1_rodata_7184, 0x4002A978, 0, 0x0001AF6C }, /* char/nin48/motp2.dat */
                { lbl_1_rodata_719C, 0x40002E50, 0, 0x00001A40 }, /* char/nin48/motc2.dat */
                { lbl_1_rodata_71B4, 0x400219D2, 0, 0x00012A88 }, /* char/nin48/mote2.dat */
                { lbl_1_rodata_40C8, 0x4004E820, 0, 0x0002E358 }, /* char/nin48/moto.dat */
                { lbl_1_rodata_71CC, 0x4002CEBA, 0, 0x0001AC10 }, /* char/nin48/motbs2.dat */
                { lbl_1_rodata_71E4, 0x4003BFE6, 0, 0x00024E48 }, /* char/nin48/motbt2.dat */
                { lbl_1_rodata_71FC, 0x4001A25C, 0, 0x0000EC58 }, /* char/nin48/motrt2.dat */
                { lbl_1_rodata_7214, 0x4000BEC4, 0, 0x0000616C }, /* char/nin48/motrm2.dat */
                { lbl_1_rodata_722C, 0x40033CDA, 0, 0x0001D2AC }, /* char/nin48/motfm2.dat */
                { lbl_1_rodata_7244, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin48/motrtoy2.dat */
                { lbl_1_rodata_725C, 0x4000B02E, 0, 0x00005BDC }, /* char/nin48/motes2.dat */
                { lbl_1_rodata_7274, 0x400168E2, 0, 0x0000CD08 }, /* char/nin48/motem2.dat */
                { lbl_1_rodata_728C, 0x4000C4EC, 0, 0x00005E34 }, /* char/nin48/motec2.dat */
                { lbl_1_rodata_72A4, 0x4002346C, 0, 0x00016348 }, /* char/nin48/motpm2.dat */
            },
            { /* Character 50 */
                { lbl_1_rodata_41FC, 0x40013AD4, 0, 0x0000DDC8 }, /* char/nin50/model0.dat */
                { lbl_1_rodata_4214, 0x4000D7E0, 0, 0x00008C38 }, /* char/nin50/model1.dat */
                { lbl_1_rodata_713C, 0x4004692A, 0, 0x0002BDA0 }, /* char/nin48/motb2.dat */
                { lbl_1_rodata_7154, 0x40022760, 0, 0x00014394 }, /* char/nin48/motr2.dat */
                { lbl_1_rodata_716C, 0x40058C62, 0, 0x00035348 }, /* char/nin48/motf2.dat */
                { lbl_1_rodata_7184, 0x4002A978, 0, 0x0001AF6C }, /* char/nin48/motp2.dat */
                { lbl_1_rodata_719C, 0x40002E50, 0, 0x00001A40 }, /* char/nin48/motc2.dat */
                { lbl_1_rodata_71B4, 0x400219D2, 0, 0x00012A88 }, /* char/nin48/mote2.dat */
                { lbl_1_rodata_40C8, 0x4004E820, 0, 0x0002E358 }, /* char/nin48/moto.dat */
                { lbl_1_rodata_71CC, 0x4002CEBA, 0, 0x0001AC10 }, /* char/nin48/motbs2.dat */
                { lbl_1_rodata_71E4, 0x4003BFE6, 0, 0x00024E48 }, /* char/nin48/motbt2.dat */
                { lbl_1_rodata_71FC, 0x4001A25C, 0, 0x0000EC58 }, /* char/nin48/motrt2.dat */
                { lbl_1_rodata_7214, 0x4000BEC4, 0, 0x0000616C }, /* char/nin48/motrm2.dat */
                { lbl_1_rodata_722C, 0x40033CDA, 0, 0x0001D2AC }, /* char/nin48/motfm2.dat */
                { lbl_1_rodata_7244, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin48/motrtoy2.dat */
                { lbl_1_rodata_725C, 0x4000B02E, 0, 0x00005BDC }, /* char/nin48/motes2.dat */
                { lbl_1_rodata_7274, 0x400168E2, 0, 0x0000CD08 }, /* char/nin48/motem2.dat */
                { lbl_1_rodata_728C, 0x4000C4EC, 0, 0x00005E34 }, /* char/nin48/motec2.dat */
                { lbl_1_rodata_72A4, 0x4002346C, 0, 0x00016348 }, /* char/nin48/motpm2.dat */
            },
            { /* Character 51 */
                { lbl_1_rodata_422C, 0x40012910, 0, 0x0000CEB0 }, /* char/nin51/model0.dat */
                { lbl_1_rodata_4244, 0x4000D4C0, 0, 0x00008968 }, /* char/nin51/model1.dat */
                { lbl_1_rodata_713C, 0x4004692A, 0, 0x0002BDA0 }, /* char/nin48/motb2.dat */
                { lbl_1_rodata_7154, 0x40022760, 0, 0x00014394 }, /* char/nin48/motr2.dat */
                { lbl_1_rodata_716C, 0x40058C62, 0, 0x00035348 }, /* char/nin48/motf2.dat */
                { lbl_1_rodata_7184, 0x4002A978, 0, 0x0001AF6C }, /* char/nin48/motp2.dat */
                { lbl_1_rodata_719C, 0x40002E50, 0, 0x00001A40 }, /* char/nin48/motc2.dat */
                { lbl_1_rodata_71B4, 0x400219D2, 0, 0x00012A88 }, /* char/nin48/mote2.dat */
                { lbl_1_rodata_40C8, 0x4004E820, 0, 0x0002E358 }, /* char/nin48/moto.dat */
                { lbl_1_rodata_71CC, 0x4002CEBA, 0, 0x0001AC10 }, /* char/nin48/motbs2.dat */
                { lbl_1_rodata_71E4, 0x4003BFE6, 0, 0x00024E48 }, /* char/nin48/motbt2.dat */
                { lbl_1_rodata_71FC, 0x4001A25C, 0, 0x0000EC58 }, /* char/nin48/motrt2.dat */
                { lbl_1_rodata_7214, 0x4000BEC4, 0, 0x0000616C }, /* char/nin48/motrm2.dat */
                { lbl_1_rodata_722C, 0x40033CDA, 0, 0x0001D2AC }, /* char/nin48/motfm2.dat */
                { lbl_1_rodata_7244, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin48/motrtoy2.dat */
                { lbl_1_rodata_725C, 0x4000B02E, 0, 0x00005BDC }, /* char/nin48/motes2.dat */
                { lbl_1_rodata_7274, 0x400168E2, 0, 0x0000CD08 }, /* char/nin48/motem2.dat */
                { lbl_1_rodata_728C, 0x4000C4EC, 0, 0x00005E34 }, /* char/nin48/motec2.dat */
                { lbl_1_rodata_72A4, 0x4002346C, 0, 0x00016348 }, /* char/nin48/motpm2.dat */
            },
            { /* Character 52 */
                { lbl_1_rodata_425C, 0x4001AE1C, 0, 0x0001157C }, /* char/nin52/model0.dat */
                { lbl_1_rodata_4274, 0x4000FFE0, 0, 0x00009BD8 }, /* char/nin52/model1.dat */
                { lbl_1_rodata_653C, 0x4003D09E, 0, 0x00026BD8 }, /* char/nin27/motb2.dat */
                { lbl_1_rodata_6554, 0x4001CB5C, 0, 0x00011928 }, /* char/nin27/motr2.dat */
                { lbl_1_rodata_656C, 0x4004BA56, 0, 0x0002DB30 }, /* char/nin27/motf2.dat */
                { lbl_1_rodata_6584, 0x4001D9BA, 0, 0x0001275C }, /* char/nin27/motp2.dat */
                { lbl_1_rodata_659C, 0x400034E6, 0, 0x00001EF0 }, /* char/nin27/motc2.dat */
                { lbl_1_rodata_65B4, 0x4001B818, 0, 0x0000F9C8 }, /* char/nin27/mote2.dat */
                { lbl_1_rodata_30F8, 0x400336E0, 0, 0x0001FB54 }, /* char/nin27/moto.dat */
                { lbl_1_rodata_65CC, 0x40024AC6, 0, 0x000161B0 }, /* char/nin27/motbs2.dat */
                { lbl_1_rodata_65E4, 0x40033428, 0, 0x0001FF84 }, /* char/nin27/motbt2.dat */
                { lbl_1_rodata_65FC, 0x40013EBC, 0, 0x0000B978 }, /* char/nin27/motrt2.dat */
                { lbl_1_rodata_6614, 0x4000A3F0, 0, 0x000051B4 }, /* char/nin27/motrm2.dat */
                { lbl_1_rodata_662C, 0x40029748, 0, 0x00017464 }, /* char/nin27/motfm2.dat */
                { lbl_1_rodata_6644, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin27/motrtoy2.dat */
                { lbl_1_rodata_665C, 0x40008E8E, 0, 0x00004890 }, /* char/nin27/motes2.dat */
                { lbl_1_rodata_6674, 0x40010250, 0, 0x00009470 }, /* char/nin27/motem2.dat */
                { lbl_1_rodata_668C, 0x4000C09C, 0, 0x0000613C }, /* char/nin27/motec2.dat */
                { lbl_1_rodata_66A4, 0x40018694, 0, 0x0000F23C }, /* char/nin27/motpm2.dat */
            },
            { /* Character 53 */
                { lbl_1_rodata_428C, 0x4001A71C, 0, 0x000112D0 }, /* char/nin53/model0.dat */
                { lbl_1_rodata_42A4, 0x4000F8E0, 0, 0x00009924 }, /* char/nin53/model1.dat */
                { lbl_1_rodata_653C, 0x4003D09E, 0, 0x00026BD8 }, /* char/nin27/motb2.dat */
                { lbl_1_rodata_6554, 0x4001CB5C, 0, 0x00011928 }, /* char/nin27/motr2.dat */
                { lbl_1_rodata_656C, 0x4004BA56, 0, 0x0002DB30 }, /* char/nin27/motf2.dat */
                { lbl_1_rodata_6584, 0x4001D9BA, 0, 0x0001275C }, /* char/nin27/motp2.dat */
                { lbl_1_rodata_659C, 0x400034E6, 0, 0x00001EF0 }, /* char/nin27/motc2.dat */
                { lbl_1_rodata_65B4, 0x4001B818, 0, 0x0000F9C8 }, /* char/nin27/mote2.dat */
                { lbl_1_rodata_30F8, 0x400336E0, 0, 0x0001FB54 }, /* char/nin27/moto.dat */
                { lbl_1_rodata_65CC, 0x40024AC6, 0, 0x000161B0 }, /* char/nin27/motbs2.dat */
                { lbl_1_rodata_65E4, 0x40033428, 0, 0x0001FF84 }, /* char/nin27/motbt2.dat */
                { lbl_1_rodata_65FC, 0x40013EBC, 0, 0x0000B978 }, /* char/nin27/motrt2.dat */
                { lbl_1_rodata_6614, 0x4000A3F0, 0, 0x000051B4 }, /* char/nin27/motrm2.dat */
                { lbl_1_rodata_662C, 0x40029748, 0, 0x00017464 }, /* char/nin27/motfm2.dat */
                { lbl_1_rodata_6644, 0x40003D7E, 0, 0x00000AE8 }, /* char/nin27/motrtoy2.dat */
                { lbl_1_rodata_665C, 0x40008E8E, 0, 0x00004890 }, /* char/nin27/motes2.dat */
                { lbl_1_rodata_6674, 0x40010250, 0, 0x00009470 }, /* char/nin27/motem2.dat */
                { lbl_1_rodata_668C, 0x4000C09C, 0, 0x0000613C }, /* char/nin27/motec2.dat */
                { lbl_1_rodata_66A4, 0x40018694, 0, 0x0000F23C }, /* char/nin27/motpm2.dat */
            },
        },
    },
};

#pragma force_active on
static ChallengeDiscResource previewActorArchiveFile = { { 0x40B, 0x40093FF8, 0x0E581000, 0x0005F484 } };
static ChallengeDiscResource previewDiscFile1 = { { 0x40B, 0x40095BB8, 0x0E5E0800, 0x0006053C } };
static ChallengeDiscResource previewAuxiliaryFile = { { 0x40B, 0x400004D8, 0x0E66C800, 0x00000340 } };
static ChallengeDiscResource previewDiscFiles3To31[29] = {
    { { 0x40B, 0x40000314, 0x0E66D000, 0x00000204 } },
    { { 0x40B, 0x40000280, 0x0E66D800, 0x000001C4 } },
    { { 0x40B, 0x4000026C, 0x0E66E000, 0x000001A0 } },
    { { 0x40B, 0x40000464, 0x0E66E800, 0x000002F0 } },
    { { 0x40B, 0x40000544, 0x0E66F000, 0x00000364 } },
    { { 0x40B, 0x400002E4, 0x0E66F800, 0x000001D4 } },
    { { 0x40B, 0x40000418, 0x0E670000, 0x000002C8 } },
    { { 0x40B, 0x40000444, 0x0E670800, 0x000002CC } },
    { { 0x40B, 0x400003D8, 0x0E671000, 0x00000278 } },
    { { 0x40B, 0x40000630, 0x0E671800, 0x0000040C } },
    { { 0x40B, 0x400001CC, 0x0E672000, 0x00000130 } },
    { { 0x40B, 0x40000448, 0x0E672800, 0x000002AC } },
    { { 0x40B, 0x40000390, 0x0E673000, 0x00000258 } },
    { { 0x40B, 0x40000394, 0x0E673800, 0x00000248 } },
    { { 0x40B, 0x400004F8, 0x0E674000, 0x00000304 } },
    { { 0x40B, 0x400003D8, 0x0E674800, 0x00000220 } },
    { { 0x40B, 0x4000033C, 0x0E675000, 0x00000238 } },
    { { 0x40B, 0x40000444, 0x0E675800, 0x000002AC } },
    { { 0x40B, 0x400001B0, 0x0E676000, 0x00000110 } },
    { { 0x40B, 0x400002C0, 0x0E676800, 0x000001D4 } },
    { { 0x40B, 0x40000168, 0x0E677000, 0x000000E4 } },
    { { 0x40B, 0x400000D8, 0x0E677800, 0x00000058 } },
    { { 0x40B, 0x40000284, 0x0E678000, 0x00000178 } },
    { { 0x40B, 0x400000C8, 0x0E678800, 0x00000050 } },
    { { 0x40B, 0x4000019C, 0x0E679000, 0x00000100 } },
    { { 0x40B, 0x40000278, 0x0E679800, 0x0000019C } },
    { { 0x40B, 0x4000021C, 0x0E67A000, 0x00000164 } },
    { { 0x40B, 0x400000C8, 0x0E67A800, 0x0000004C } },
    { { 0x40B, 0x40000145, 0x0E67B000, 0x000000A4 } },
};
static ChallengeDiscResource previewCharacterExtras[54] = {
    { { 0x40B, 0x40014D14, 0x18941800, 0x0000D8F8 } },
    { { 0x40B, 0x40015488, 0x1894F800, 0x0000D818 } },
    { { 0x40B, 0x40018270, 0x1895D800, 0x0000F8DC } },
    { { 0x40B, 0x4001623C, 0x1896D800, 0x0000E490 } },
    { { 0x40B, 0x40011E6C, 0x1897C000, 0x0000A778 } },
    { { 0x40B, 0x40011FD8, 0x18986800, 0x0000A850 } },
    { { 0x40B, 0x4001350C, 0x18991800, 0x0000C468 } },
    { { 0x40B, 0x40013EEC, 0x1899E000, 0x0000BEAC } },
    { { 0x40B, 0x40013F68, 0x189AA000, 0x0000BE84 } },
    { { 0x40B, 0x40017428, 0x189B6000, 0x0000E704 } },
    { { 0x40B, 0x40013954, 0x189C4800, 0x0000C884 } },
    { { 0x40B, 0x400131A8, 0x189D1800, 0x0000C35C } },
    { { 0x40B, 0x400109FC, 0x189DE000, 0x0000AA9C } },
    { { 0x40B, 0x40013C48, 0x189E9000, 0x0000BA28 } },
    { { 0x40B, 0x4000836C, 0x189F5000, 0x00006454 } },
    { { 0x40B, 0x40013C0C, 0x189FB800, 0x0000BEE4 } },
    { { 0x40B, 0x40007038, 0x18A07800, 0x00004CAC } },
    { { 0x40B, 0x400149F0, 0x18A0C800, 0x0000D820 } },
    { { 0x40B, 0x40008430, 0x18A1A800, 0x00005FE0 } },
    { { 0x40B, 0x40013938, 0x18A20800, 0x0000B038 } },
    { { 0x40B, 0x4001098C, 0x18A2C000, 0x0000AA3C } },
    { { 0x40B, 0x40010C64, 0x18A37000, 0x0000A444 } },
    { { 0x40B, 0x40010C64, 0x18A37000, 0x0000A444 } },
    { { 0x40B, 0x40010C64, 0x18A37000, 0x0000A444 } },
    { { 0x40B, 0x4000EDB8, 0x18A41800, 0x000090C0 } },
    { { 0x40B, 0x4000EDB8, 0x18A41800, 0x000090C0 } },
    { { 0x40B, 0x4000EDB8, 0x18A41800, 0x000090C0 } },
    { { 0x40B, 0x400143A8, 0x18A4B000, 0x0000C2A4 } },
    { { 0x40B, 0x400152A0, 0x18A57800, 0x0000DE78 } },
    { { 0x40B, 0x40013C48, 0x189E9000, 0x0000BA28 } },
    { { 0x40B, 0x40013C48, 0x189E9000, 0x0000BA28 } },
    { { 0x40B, 0x40013C48, 0x189E9000, 0x0000BA28 } },
    { { 0x40B, 0x40013C48, 0x189E9000, 0x0000BA28 } },
    { { 0x40B, 0x400144D8, 0x18A65800, 0x0000CCBC } },
    { { 0x40B, 0x400144D8, 0x18A65800, 0x0000CCBC } },
    { { 0x40B, 0x400144D8, 0x18A65800, 0x0000CCBC } },
    { { 0x40B, 0x400144D8, 0x18A65800, 0x0000CCBC } },
    { { 0x40B, 0x4000B7DC, 0x18A72800, 0x00006E3C } },
    { { 0x40B, 0x40001918, 0x18A79800, 0x00000CF4 } },
    { { 0x40B, 0x400148FC, 0x18A7A800, 0x0000D9D8 } },
    { { 0x40B, 0x400049BC, 0x18A88800, 0x00003804 } },
    { { 0x40B, 0x4000495C, 0x18A8C800, 0x000037C8 } },
    { { 0x40B, 0x400109FC, 0x189DE000, 0x0000AA9C } },
    { { 0x40B, 0x4001098C, 0x18A2C000, 0x0000AA3C } },
    { { 0x40B, 0x40007038, 0x18A07800, 0x00004CAC } },
    { { 0x40B, 0x40007038, 0x18A07800, 0x00004CAC } },
    { { 0x40B, 0x40007038, 0x18A07800, 0x00004CAC } },
    { { 0x40B, 0x40007038, 0x18A07800, 0x00004CAC } },
    { { 0x40B, 0x40011210, 0x18A90000, 0x0000ADD4 } },
    { { 0x40B, 0x40011210, 0x18A90000, 0x0000ADD4 } },
    { { 0x40B, 0x40011210, 0x18A90000, 0x0000ADD4 } },
    { { 0x40B, 0x40011210, 0x18A90000, 0x0000ADD4 } },
    { { 0x40B, 0x40010908, 0x18A9B000, 0x0000A7D4 } },
    { { 0x40B, 0x4000EDA8, 0x18AA5800, 0x00009B8C } },
};
#pragma force_active reset
