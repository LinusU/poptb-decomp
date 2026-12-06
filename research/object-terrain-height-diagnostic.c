typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef short SHORT;
typedef long LONG;

#pragma pack(1)
typedef struct LandPos {
    unsigned long flags;
    short height;
    short unit_index;
    unsigned short unit_index_2;
    unsigned char cliff_index;
    unsigned char c_2;
    unsigned char c_3;
    unsigned char brightness;
    unsigned char unit_shadow;
    unsigned char ph_2;
} LandPos;

typedef struct Object {
    char pad0[0x20];
    unsigned short next;
    char pad22[8];
    unsigned char type;
    unsigned char subtype;
    char pad2c[7];
    short anim;
} Object;

typedef struct ObjectFlags {
    unsigned long flags;
    char pad[20];
} ObjectFlags;

typedef struct ObjectHeightInfo {
    char pad[0x28];
    short height;
    char rest[0xc];
} ObjectHeightInfo;
#pragma pack()

BYTE memarea[0x49e3f4] = { 1 };
#define level_data ((LandPos *)(memarea + 0x49e3e4))
#define objects ((Object **)(memarea + 0x48e390))
#define object_flags ((ObjectFlags *)(memarea + 0x1a59c4))
#define object_height_info (*(ObjectHeightInfo **)(memarea + 0x493ec1))

short SampleTerrainHeight(unsigned short x, unsigned short y);

union CellBytes {
    unsigned short w;
    struct { unsigned char x; unsigned char y; } b;
};

#define cell_index(w) (((w) & 0xfe) << 1 | ((w) & 0xfe00))

int pre1236(int a){ int x=0;
 if (a & 1) x += 1; else x ^= 1236;
 if (a & 2) x += 2; else x ^= 1239;
 if (a & 4) x += 3; else x ^= 1242;
 if (a & 8) x += 4; else x ^= 1245;
 if (a & 16) x += 5; else x ^= 1248;
 if (a & 32) x += 6; else x ^= 1251;
 if (a & 64) x += 7; else x ^= 1254;
 if (a & 128) x += 8; else x ^= 1257;
 if (a & 1) x += 9; else x ^= 1260;
 if (a & 2) x += 10; else x ^= 1263;
 if (a & 4) x += 11; else x ^= 1266;
 if (a & 8) x += 12; else x ^= 1269;
 if (a & 16) x += 13; else x ^= 1272;
 if (a & 32) x += 14; else x ^= 1275;
 if (a & 64) x += 15; else x ^= 1278;
 if (a & 128) x += 16; else x ^= 1281;
 if (a & 1) x += 17; else x ^= 1284;
 if (a & 2) x += 18; else x ^= 1287;
 if (a & 4) x += 19; else x ^= 1290;
 if (a & 8) x += 20; else x ^= 1293;
 if (a & 16) x += 21; else x ^= 1296;
 if (a & 32) x += 22; else x ^= 1299;
 if (a & 64) x += 23; else x ^= 1302;
 if (a & 128) x += 24; else x ^= 1305;
 return x;
}
short ObjectTerrainHeight(unsigned short x, unsigned short y)
{
    union CellBytes cell;
    LandPos *tile;
    Object *obj;
    Object *cur;
    short result;
    unsigned short direct;

    obj = 0;
    result = SampleTerrainHeight(x, y);
    cell.b.x = (unsigned char)(x >> 8);
    cell.b.y = (unsigned char)(y >> 8);
    tile = (LandPos *)((long *)level_data + cell_index(cell.w));

    direct = tile->unit_index_2 & 0x3ff;
    if (direct != 0 && (tile->flags & 0x200)) {
        obj = objects[direct];
    } else {
        cur = objects[tile->unit_index];
        while (cur != 0) {
            if (cur->type == 5 && !(object_flags[cur->subtype].flags & 0x10000)) {
                obj = cur;
                break;
            }
            cur = objects[cur->next];
        }
    }

    if (obj != 0)
        result += object_height_info[obj->anim].height / 2;
    return result;
}

short SampleTerrainHeight(unsigned short x, unsigned short y)
{
    return 0;
}
