// @rom:7fc042

void FUN_rom_7fc042(uint param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  int iVar7;
  bool bVar8;
  
  iVar4 = 0;
  iRam0054 = param_2;
  while( true ) {
    puVar6 = *(undefined1 **)((uint3)(byte)iRam0054 << 0x10 | (uint3)param_1 & 0xfffffe);
    if (puVar6 == (undefined1 *)0x0) break;
    iVar2 = iRam0054 + iVar4 + (uint)(0xfffd < param_1);
    iRam0054._0_1_ = (byte)iVar2;
    iVar7 = *(int *)((uint3)(byte)iRam0054 << 0x10 | (uint3)(param_1 + 2) & 0xfffffe);
    uVar1 = param_1 + 4;
    iVar2 = iVar2 + iVar4 + (uint)(0xfffd < param_1 + 2);
    iRam0054._0_1_ = (byte)iVar2;
    uVar3 = *(uint *)((uint3)(byte)iRam0054 << 0x10 | (uint3)uVar1 & 0xfffffe);
    param_1 = param_1 + 6;
    iRam0054 = iVar2 + iVar4 + (uint)(0xfffd < uVar1);
    DSWPAG = uVar3 >> 7;
    if ((uVar3 & 0x7f) == 0) {
      do {
        *puVar6 = 0;
        bVar8 = puVar6 == (undefined1 *)0xffff;
        puVar6 = puVar6 + 1;
        if (bVar8) {
          DSWPAG = DSWPAG + 1;
          puVar6 = (undefined1 *)((uint)puVar6 | 0x8000);
        }
        bVar8 = iVar7 != 0;
        iVar7 = iVar7 + -1;
      } while (bVar8 && iVar7 != 0);
    }
    else {
      uVar5 = FUN_rom_7fc086();
      param_1 = (uint)((ulong)uVar5 >> 0x10);
      iVar4 = (int)uVar5;
    }
  }
  return;
}


// @rom:7fc086

long FUN_rom_7fc086(int param_1,uint param_2,undefined1 *param_3,int param_4,uint param_5)

{
  undefined1 uVar1;
  undefined2 uVar2;
  uint uVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  bool bVar7;
  
  do {
    if (param_3 < (undefined1 *)0xfffe &&
        !CARRY2((uint)(param_3 + 2),(uint)((param_5 & 0x2000) != 0))) {
      uVar2 = *(undefined2 *)((uint3)(byte)iRam0054 << 0x10 | (uint3)param_2 & 0xfffffe);
      *param_3 = (char)uVar2;
      iVar6 = param_4 + -1;
      puVar4 = param_3 + 1;
      if (iVar6 != 0) {
        puVar4 = param_3 + 2;
        param_3[1] = (char)((uint)uVar2 >> 8);
        iVar6 = param_4 + -2;
        if ((iVar6 != 0) && (param_5 != 0)) {
          uVar1 = 0;
          if ((param_2 & 1) == 0) {
            uVar1 = *(undefined1 *)(CONCAT12((byte)iRam0054,param_2) | 1);
          }
          param_3 = param_3 + 3;
          *puVar4 = uVar1;
          goto LAB_rom_7fc0b8;
        }
      }
    }
    else {
      uVar3 = *(uint *)((uint3)(byte)iRam0054 << 0x10 | (uint3)param_2 & 0xfffffe);
      if ((param_2 & 1) != 0) {
        uVar3 = uVar3 >> 8;
      }
      *param_3 = (char)uVar3;
      puVar4 = param_3 + 1;
      if (param_3 == (undefined1 *)0xffff) {
        DSWPAG = DSWPAG + 1;
        puVar4 = (undefined1 *)((uint)puVar4 | 0x8000);
      }
      iVar6 = param_4 + -1;
      if (iVar6 != 0) {
        uVar3 = *(uint *)((uint3)(byte)iRam0054 << 0x10 | (uint3)(param_2 + 2) & 0xfffffe);
        if ((param_2 + 2 & 1) != 0) {
          uVar3 = uVar3 >> 8;
        }
        *puVar4 = (char)uVar3;
        puVar5 = puVar4 + 1;
        if (puVar4 == (undefined1 *)0xffff) {
          DSWPAG = DSWPAG + 1;
          puVar5 = (undefined1 *)((uint)puVar5 | 0x8000);
        }
        iVar6 = param_4 + -2;
        puVar4 = puVar5;
        if ((iVar6 != 0) && (param_5 != 0)) {
          uVar1 = 0;
          if ((param_2 & 1) == 0) {
            uVar1 = *(undefined1 *)(CONCAT12((byte)iRam0054,param_2) | 1);
          }
          *puVar5 = uVar1;
          param_3 = puVar5 + 1;
          if (puVar5 == (undefined1 *)0xffff) {
            DSWPAG = DSWPAG + 1;
            param_3 = (undefined1 *)((uint)param_3 | 0x8000);
          }
LAB_rom_7fc0b8:
          iVar6 = param_4 + -3;
          puVar4 = param_3;
        }
      }
    }
    bVar7 = 0xfffd < param_2;
    param_2 = param_2 + 2;
    iRam0054 = iRam0054 + param_1 + (uint)bVar7;
    param_3 = puVar4;
    param_4 = iVar6;
    if (iVar6 == 0) {
      return (ulong)param_2 << 0x10;
    }
  } while( true );
}


// @rom:7fc6a6

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong aux_7fc6a6(void)

{
  uint uVar1;
  
  uVar1 = _DAT_ram_0e64;
  _DAT_ram_0e54 = _DAT_ram_0e54 & 0xfffc;
  _DAT_ram_0e32 = 0;
  _DAT_ram_0e64 =
       (((((((((((((((((((((((((((((((((((((((((((((((((((_DAT_ram_0e64 & 0xfffd | 0x4003) & 0xbfff
                                                        | 0x4003) & 0xfffd | 0x4003) & 0xbfff |
                                                      0x4003) & 0xfffd | 0x4003) & 0xbfff | 0x4003)
                                                    & 0xfffd | 0x4003) & 0xbfff | 0x4003) & 0xfffd |
                                                 0x4003) & 0xbfff | 0x4003) & 0xfffd | 0x4003) &
                                               0xbfff | 0x4003) & 0xfffd | 0x4003) & 0xbfff | 0x4003
                                            ) & 0xfffd | 0x4003) & 0xbfff | 0x4003) & 0xfffd |
                                         0x4003) & 0xbfff | 0x4003) & 0xfffd | 0x4003) & 0xbfff |
                                      0x4003) & 0xfffd | 0x4003) & 0xbfff | 0x4003) & 0xfffd |
                                   0x4003) & 0xbfff | 0x4003) & 0xfffd | 0x4003) & 0xbfff | 0x4003)
                                & 0xfffd | 0x4003) & 0xbfff | 0x4003) & 0xfffd | 0x4003) & 0xbfff |
                            0x4003) & 0xfffd | 0x4003) & 0xbfff | 0x4003) & 0xfffd | 0x4003) &
                         0xbfff | 0x4003) & 0xfffd | 0x4003) & 0xbfff | 0x4003) & 0xfffd | 0x4003) &
                     0xbfff | 0x4003) & 0xfffd | 0x4003) & 0xbfff | 0x4003) & 0xfffd | 0x4003) &
                 0xbfff | 0x4003) & 0xfffd | 0x4003) & 0xbfff | 0x4003) & 0xfffd | 0x4003) & 0xbfff
            | 0x4003) & 0xfffd | 0x4003) & 0xbfff | 0x4003) & 0xfffd | 0x4003) & 0xbfff | 0x4003) &
        0xfffd | 0x4003) & 0xbfff | 0x4003;
  return (((((((((((((((((((((((((((((((((((((((((((((((((((CONCAT22(uVar1,&DAT_ram_0e64) &
                                                            0xfffdffff | 0x40030000) & 0xbfffffff |
                                                          0x40030000) & 0xfffdffff | 0x40030000) &
                                                         0xbfffffff | 0x40030000) & 0xfffdffff |
                                                       0x40030000) & 0xbfffffff | 0x40030000) &
                                                      0xfffdffff | 0x40030000) & 0xbfffffff |
                                                    0x40030000) & 0xfffdffff | 0x40030000) &
                                                   0xbfffffff | 0x40030000) & 0xfffdffff |
                                                 0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff
                                               | 0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff
                                             | 0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff |
                                           0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff |
                                         0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff |
                                       0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff |
                                     0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff |
                                   0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff | 0x40030000)
                                 & 0xbfffffff | 0x40030000) & 0xfffdffff | 0x40030000) & 0xbfffffff
                              | 0x40030000) & 0xfffdffff | 0x40030000) & 0xbfffffff | 0x40030000) &
                            0xfffdffff | 0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff |
                         0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff | 0x40030000) &
                       0xbfffffff | 0x40030000) & 0xfffdffff | 0x40030000) & 0xbfffffff | 0x40030000
                    ) & 0xfffdffff | 0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff |
                 0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff | 0x40030000) & 0xbfffffff |
              0x40030000) & 0xfffdffff | 0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff |
           0x40030000) & 0xbfffffff | 0x40030000) & 0xfffdffff | 0x40030000) & 0xbfffffff |
         0x40030000;
}


// @rom:7fd2f4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_7fd2f4(int param_1)

{
  bool bVar1;
  undefined2 local_2;
  undefined2 uStack_4;
  
  if (param_1 == 0) {
    _DAT_ram_0e54 = _DAT_ram_0e54 & 0xfffe | 2;
  }
  else {
    _DAT_ram_0e54 = _DAT_ram_0e54 | 3;
  }
  _DAT_ram_0e32 = 0;
  _DAT_ram_0e64 = _DAT_ram_0e64 & 0xfffd;
  local_2 = 0;
  uStack_4 = 0;
  while( true ) {
    _DAT_ram_0e64 = _DAT_ram_0e64 | 0x4003;
    if ((local_2 != 0xffff || uStack_4 != (local_2 != 0xffff)) &&
        (int)(uint)(local_2 != 0xffff) <= (int)uStack_4) break;
    _DAT_ram_0e32 = 0xf0f0;
    _DAT_ram_0e64 = _DAT_ram_0e64 & 0xbfff;
    bVar1 = 0xfffe < local_2;
    local_2 = local_2 + 1;
    uStack_4 = uStack_4 + bVar1;
  }
  return 0xffff;
}


// @rom:7fd5e8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_7fd5e8(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined4 in_W1W0;
  int iVar4;
  uint uVar5;
  int iVar6;
  undefined4 in_W3W2;
  bool bVar7;
  undefined2 local_4;
  undefined2 local_a;
  undefined2 local_c;
  
  iVar3 = (int)in_W1W0;
  iVar4 = (int)((ulong)in_W1W0 >> 0x10);
  uVar5 = (uint)in_W3W2;
  _DAT_ram_0e54 = _DAT_ram_0e54 & 0xfffe | 2;
  uVar1 = (uVar5 ^ 1) & 1;
  uVar2 = (uVar5 + iVar3 ^ 1) & 1;
  if (uVar1 == 0) {
    local_a = 0;
    while( true ) {
      bVar7 = -1 < local_a - iVar4;
      if ((bVar7 || SBORROW2(local_a,iVar4)) && (!bVar7 || !SBORROW2(local_a,iVar4))) break;
      _DAT_ram_0e32 = -0x810;
      _DAT_ram_0e64 = (_DAT_ram_0e64 & 0xfffd | 0x4003) & 0xbfff | 0x4003;
      local_a = local_a + 1;
    }
  }
  if (uVar1 == 0 && uVar2 == 0) {
    local_4 = iVar3 / 2 + -1;
  }
  else {
    local_4 = iVar3 / 2;
  }
  iVar6 = 2;
  local_a = 0;
  while( true ) {
    bVar7 = -1 < local_a - iVar4;
    if ((bVar7 || SBORROW2(local_a,iVar4)) && (!bVar7 || !SBORROW2(local_a,iVar4))) break;
    iVar6 = local_a * 0xf0;
    _DAT_ram_0e32 = iVar6 + (int)(uVar5 + 1) / 2 + (int)((ulong)in_W3W2 >> 0x10) * 0xf0;
    _DAT_ram_0e64 = _DAT_ram_0e64 & 0xfffd;
    local_c = 0;
    while( true ) {
      _DAT_ram_0e64 = _DAT_ram_0e64 | 0x4003;
      bVar7 = -1 < local_c - local_4;
      if ((bVar7 || SBORROW2(local_c,local_4)) && (!bVar7 || !SBORROW2(local_c,local_4))) break;
      _DAT_ram_0e32 = -0x809;
      _DAT_ram_0e64 = _DAT_ram_0e64 & 0xbfff;
      local_c = local_c + 1;
    }
    local_a = local_a + 1;
  }
  if (uVar2 == 0) {
    iVar6 = (int)(uVar5 + iVar3) / 2;
    local_a = 0;
    while( true ) {
      bVar7 = -1 < local_a - iVar4;
      if ((bVar7 || SBORROW2(local_a,iVar4)) && (!bVar7 || !SBORROW2(local_a,iVar4))) break;
      _DAT_ram_0e32 = -0xf09;
      _DAT_ram_0e64 = (_DAT_ram_0e64 & 0xfffd | 0x4003) & 0xbfff | 0x4003;
      local_a = local_a + 1;
    }
  }
  return iVar6;
}


// @rom:7fd86e

void aux_7fd86e(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  aux_7fd5e8(param_5 + param_1,param_5,param_3,param_4);
  aux_7fd5e8(param_5 + param_1,param_5,param_3,param_4 + param_2);
  aux_7fd5e8(param_5,param_2 - param_5,param_3,param_4 + param_5);
  aux_7fd5e8(param_5,param_2 - param_5,param_3 + param_1,param_4 + param_5);
  return;
}


// @rom:7fd8c4

/* WARNING: Removing unreachable block (rom,0x7fd912) */
/* WARNING: Removing unreachable block (rom,0x7fd91c) */
/* WARNING: Removing unreachable block (rom,0x7fd98a) */
/* WARNING: Removing unreachable block (rom,0x7fd994) */
/* WARNING: Removing unreachable block (rom,0x7fd9ae) */
/* WARNING: Removing unreachable block (rom,0x7fd9c6) */
/* WARNING: Removing unreachable block (rom,0x7fd9de) */
/* WARNING: Removing unreachable block (rom,0x7fd9f0) */
/* WARNING: Removing unreachable block (rom,0x7fda08) */
/* WARNING: Removing unreachable block (rom,0x7fda12) */
/* WARNING: Removing unreachable block (rom,0x7fda1c) */
/* WARNING: Removing unreachable block (rom,0x7fda2a) */
/* WARNING: Removing unreachable block (rom,0x7fda42) */
/* WARNING: Removing unreachable block (rom,0x7fda5a) */
/* WARNING: Removing unreachable block (rom,0x7fda4c) */
/* WARNING: Removing unreachable block (rom,0x7fda34) */
/* WARNING: Removing unreachable block (rom,0x7fd9fa) */
/* WARNING: Removing unreachable block (rom,0x7fd9ea) */
/* WARNING: Removing unreachable block (rom,0x7fd9d0) */
/* WARNING: Removing unreachable block (rom,0x7fd9b8) */
/* WARNING: Removing unreachable block (rom,0x7fd9a0) */
/* WARNING: Removing unreachable block (rom,0x7fda5c) */
/* WARNING: Removing unreachable block (rom,0x7fda68) */
/* WARNING: Removing unreachable block (rom,0x7fdaa2) */
/* WARNING: Removing unreachable block (rom,0x7fdaa8) */
/* WARNING: Removing unreachable block (rom,0x7fdab4) */
/* WARNING: Removing unreachable block (rom,0x7fdab6) */
/* WARNING: Removing unreachable block (rom,0x7fdac2) */
/* WARNING: Removing unreachable block (rom,0x7fdabe) */
/* WARNING: Removing unreachable block (rom,0x7fdace) */
/* WARNING: Removing unreachable block (rom,0x7fdad6) */
/* WARNING: Removing unreachable block (rom,0x7fdae0) */
/* WARNING: Removing unreachable block (rom,0x7fdc2c) */
/* WARNING: Removing unreachable block (rom,0x7fdafa) */
/* WARNING: Removing unreachable block (rom,0x7fdb16) */
/* WARNING: Removing unreachable block (rom,0x7fdb36) */
/* WARNING: Removing unreachable block (rom,0x7fdb04) */
/* WARNING: Removing unreachable block (rom,0x7fdb0c) */
/* WARNING: Removing unreachable block (rom,0x7fd95c) */
/* WARNING: Removing unreachable block (rom,0x7fdc32) */
/* WARNING: Removing unreachable block (rom,0x7fdc3c) */
/* WARNING: Removing unreachable block (rom,0x7fdc38) */
/* WARNING: Removing unreachable block (rom,0x7fdc3e) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_7fd8c4(void)

{
  _DAT_ram_1282 = _DAT_ram_0740;
  FUN_rom_7fe090();
  FUN_rom_7fe60c();
  do {
  } while( true );
}


// @rom:7fdc40

/* WARNING: Heritage AFTER dead removal. Example location: W1 : 0x7fdc54 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

undefined2 FUN_rom_7fdc40(void)

{
  uint uVar1;
  char cVar2;
  undefined2 uVar3;
  undefined4 in_W1W0;
  undefined4 uVar4;
  undefined3 uVar5;
  byte bVar6;
  uint local_2;
  uint uStack_4;
  undefined2 local_6;
  int local_a;
  int local_c;
  int local_e;
  char local_10 [2];
  undefined2 local_12;
  undefined2 local_14;
  ulong local_16;
  
  local_c = 0x10;
  local_a = 0xb4;
  local_2 = 0;
  uStack_4 = 0;
  local_16 = 0x7fdc57;
  bVar6 = 0;
  aux_7fd3b8(0x8c,(int)((ulong)in_W1W0 >> 0x10),0xc688);
  local_6 = 0;
  while( true ) {
    while( true ) {
      local_16 = (ulong)bVar6 | 0x7fdc62;
      bVar6 = 0;
      FUN_rom_7fde0e((int)&local_14 + 1);
      local_16 = (ulong)bVar6 | 0x7fdc68;
      bVar6 = 0;
      FUN_rom_7fde0e(&local_14);
      local_16 = (ulong)bVar6 | 0x7fdc6e;
      bVar6 = 0;
      FUN_rom_7fde0e((int)&local_12 + 1);
      local_16 = (ulong)bVar6 | 0x7fdc72;
      bVar6 = 0;
      FUN_rom_7fde0e(&local_12);
      cVar2 = (char)local_12 + local_12._1_1_ + (char)local_14 + local_14._1_1_;
      uVar1 = local_14 & 1;
      local_14 = local_14 >> 1;
      local_12 = (uint)(uVar1 != 0) * -0x8000 | local_12 >> 1;
      local_e = 0;
      while( true ) {
        if (0x1ff < local_e) break;
        local_16 = (ulong)bVar6 | 0x7fdcb2;
        bVar6 = 0;
        FUN_rom_7fde0e(local_e + 0x107e);
        cVar2 = cVar2 + *(char *)(local_e + 0x107e);
        local_e = local_e + 1;
      }
      local_16 = (ulong)bVar6 | 0x7fdcd4;
      bVar6 = 0;
      FUN_rom_7fde0e(local_10);
      uVar1 = local_14;
      if ((char)(cVar2 + local_10[0]) == '\0') break;
      local_16 = (ulong)bVar6 | 0x7fdcf0;
      bVar6 = 0;
      FUN_rom_7fde6e(0x4e);
    }
    if (local_12 == 0xfffa && local_14 + 0x8001 == (uint)(local_12 < 0xfffa)) break;
    if ((local_14 < uStack_4 || local_14 < uStack_4 + (local_12 < local_2)) ||
        local_12 == local_2 && local_14 - uStack_4 == (uint)(local_12 < local_2)) {
      in_W1W0 = CONCAT22(local_14,local_12);
      if (local_14 < uStack_4 || local_14 < uStack_4 + (local_12 < local_2)) {
        local_16 = (ulong)bVar6 | 0x7fdd28;
        bVar6 = 0;
        uVar3 = (undefined2)CONCAT31((int3)((ulong)in_W1W0 >> 8),0x41);
        in_W1W0 = CONCAT22(local_14,uVar3);
        FUN_rom_7fde6e(uVar3);
      }
      else if ((local_14 < 5 || local_14 < (local_12 < 0x57fe) + 5) ||
               local_12 == 0x57fe && local_14 - 5 == (uint)(local_12 < 0x57fe)) {
        local_16 = (ulong)bVar6 | 0x7fdd40;
        bVar6 = 0;
        FUN_rom_7fdff8(0x107e,local_14,local_12,local_14);
                    /* WARNING: Ignoring partial resolution of indirect */
        DAT_ram_0e42 = DAT_ram_0e42 & 0xbf | (~(DAT_ram_0e42 >> 6 & 1) & 1) << 6;
        local_16 = (ulong)bVar6 | 0x7fdd6a;
        bVar6 = 0;
        aux_7fd5e8(2,uVar1,local_c,local_a);
        local_c = local_c + 2;
        if (0x1c8 < local_c) {
          local_c = 0x10;
          local_a = local_a + 0xc;
        }
        local_2 = local_12 + 0x100;
        uStack_4 = local_14 + (0xfeff < local_12);
        local_16 = (ulong)bVar6 | 0x7fdd92;
        bVar6 = 0;
        uVar3 = (undefined2)CONCAT31((int3)(CONCAT22(local_14,local_12) >> 8),0x41);
        in_W1W0 = CONCAT22(local_14,uVar3);
        FUN_rom_7fde6e(uVar3);
      }
    }
    else {
      local_16 = (ulong)bVar6 | 0x7fdd18;
      bVar6 = 0;
      uVar3 = (undefined2)CONCAT31((int3)(CONCAT22(local_14,local_12) >> 8),0x50);
      in_W1W0 = CONCAT22(local_14,uVar3);
      FUN_rom_7fde6e(uVar3);
    }
  }
  local_16 = (ulong)bVar6 | 0x7fdd08;
  bVar6 = 0;
  aux_7fd3b8(0,(int)((ulong)in_W1W0 >> 0x10),0xc69d);
  _DAT_ram_0e42 = _DAT_ram_0e42 & 0xffbf;
  local_16 = (ulong)bVar6 | 0x7fdd9c;
  bVar6 = 0;
  uVar4 = FUN_rom_7fe69a(0);
  if ((int)uVar4 == 0 && (int)((ulong)uVar4 >> 0x10) == 0) {
    local_16 = (ulong)bVar6 | 0x7fddc0;
    FUN_rom_7fde6e((int)CONCAT31((int3)((ulong)uVar4 >> 8),0x42));
  }
  else {
    local_16 = (ulong)bVar6 | 0x7fdda4;
    bVar6 = 0;
    uVar4 = FUN_rom_7fdeb2();
    uVar5 = (undefined3)((ulong)uVar4 >> 8);
    if ((int)uVar4 == 0 && (int)((ulong)uVar4 >> 0x10) == 0) {
      local_16 = (ulong)bVar6 | 0x7fddba;
      FUN_rom_7fde6e((int)CONCAT31(uVar5,0x42));
    }
    else {
      local_16 = (ulong)bVar6 | 0x7fddae;
      FUN_rom_7fde6e((int)CONCAT31(uVar5,0x46));
      local_6 = 1;
    }
  }
  do {
  } while ((DAT_ram_0233 & 1) == 0);
  return local_6;
}


// @rom:7fddd0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_rom_7fddd0(uint param_1)

{
  _DAT_ram_010e =
       (int)((ulong)param_1 * 0xd240 >> 0x10) + param_1 * 0x3df + ((int)param_1 >> 0xf) * -0x2dc0;
  _DAT_ram_010c = (int)((ulong)param_1 * 0xd240);
  do {
  } while ((DAT_ram_0801 & 1) == 0);
  _DAT_ram_0110 = _DAT_ram_0110 & 0x7fff;
  return;
}


// @rom:7fde0e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

undefined3 FUN_rom_7fde0e(undefined1 *param_1)

{
  bool bVar1;
  undefined1 uVar2;
  
  bVar1 = false;
  do {
    while( true ) {
      do {
        if (bVar1) {
          if ((DAT_ram_0e63 & 2) != 0) {
            _DAT_ram_0e04 = _DAT_ram_0e04 & 0xfffe;
          }
        }
        else if (!bVar1) {
          bVar1 = true;
        }
      } while ((_DAT_ram_0232 & 4) != 0);
      if ((_DAT_ram_0232 & 2) == 0) break;
      _DAT_ram_0232 = _DAT_ram_0232 & 0xfffd;
    }
  } while ((_DAT_ram_0232 & 1) == 0);
  uVar2 = (undefined1)_DAT_ram_0236;
  *param_1 = uVar2;
  return CONCAT12(uVar2,param_1);
}


// @rom:7fde6e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * FUN_rom_7fde6e(char param_1)

{
  do {
  } while ((DAT_ram_0233 & 1) == 0);
  _DAT_ram_0234 = (int)param_1;
  return &DAT_ram_0234;
}


// @rom:7fde86

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_rom_7fde86(char *param_1)

{
  char *local_2;
  
  local_2 = param_1;
  while( true ) {
    if (*local_2 == '\0') break;
    do {
    } while ((DAT_ram_0233 & 1) == 0);
    _DAT_ram_0234 = (int)*local_2;
    local_2 = local_2 + 1;
  }
  return;
}


// @rom:7fdeb2

/* WARNING: Heritage AFTER dead removal. Example location: W1 : 0x7fdecc */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

ulonglong FUN_rom_7fdeb2(void)

{
  undefined4 in_W1W0;
  bool bVar1;
  undefined2 local_2;
  undefined2 uStack_4;
  undefined2 local_6;
  undefined2 local_8;
  
  local_2 = 0;
  uStack_4 = 0;
  local_6 = 0;
  local_8 = 0;
  while( true ) {
    if ((4 < local_8 && (local_6 < 0x57fe) + 5 <= local_8) &&
        (local_6 != 0x57fe || local_8 - 5 != (uint)(local_6 < 0x57fe))) break;
    in_W1W0 = FUN_rom_7fe69a(local_8,(int)((ulong)in_W1W0 >> 0x10),local_6);
    bVar1 = CARRY2((uint)in_W1W0,local_2);
    local_2 = (uint)in_W1W0 + local_2;
    uStack_4 = (int)((ulong)in_W1W0 >> 0x10) + uStack_4 + (uint)bVar1;
    bVar1 = 0xfffd < local_6;
    local_6 = local_6 + 2;
    local_8 = local_8 + bVar1;
  }
  return CONCAT44(CONCAT22(uStack_4,local_2),(ulong)local_2) & 0xffffffffffffff;
}


// @rom:7fdf28

ulong FUN_rom_7fdf28(char *param_1,byte param_2)

{
  byte bVar1;
  char local_2;
  
  bVar1 = param_2 >> 4;
  if (bVar1 < 10) {
    local_2 = bVar1 + 0x30;
  }
  else {
    local_2 = bVar1 + 0x37;
  }
  *param_1 = local_2;
  param_2 = param_2 & 0xf;
  if (param_2 < 10) {
    local_2 = param_2 + 0x30;
  }
  else {
    local_2 = param_2 + 0x37;
  }
  param_1[1] = local_2;
  param_1[2] = '\0';
  return CONCAT22(param_1 + 2,param_1) & 0xffffff00;
}


// @rom:7fdf80

void aux_7fdf80(undefined1 param_1)

{
  byte bVar1;
  undefined1 auStack_2 [4];
  undefined1 local_6;
  ulong uStack_8;
  
  uStack_8 = 0x7fdf8b;
  bVar1 = 0;
  local_6 = param_1;
  FUN_rom_7fdf28(auStack_2,param_1);
  uStack_8 = (ulong)bVar1 | 0x7fdf8e;
  FUN_rom_7fde86(auStack_2);
  return;
}


// @rom:7fdf92

void aux_7fdf92(undefined2 param_1)

{
  undefined1 extraout_var;
  undefined1 local_2;
  undefined1 uStack_3;
  
  uStack_3 = (undefined1)((uint)param_1 >> 8);
  aux_7fdf80(CONCAT11(uStack_3,uStack_3));
  local_2 = (undefined1)param_1;
  aux_7fdf80(CONCAT11(extraout_var,local_2));
  return;
}


// @rom:7fdfa6

void aux_7fdfa6(void)

{
  undefined4 in_W1W0;
  undefined4 uVar1;
  undefined1 local_2;
  undefined1 uStack_3;
  undefined1 uStack_4;
  undefined1 uStack_5;
  
  uStack_5 = (undefined1)((ulong)in_W1W0 >> 0x18);
  uVar1 = aux_7fdf80((int)CONCAT31((int3)((ulong)in_W1W0 >> 8),uStack_5));
  uStack_4 = (undefined1)((ulong)in_W1W0 >> 0x10);
  uVar1 = aux_7fdf80((int)CONCAT31((int3)((ulong)uVar1 >> 8),uStack_4));
  uStack_3 = (undefined1)((ulong)in_W1W0 >> 8);
  uVar1 = aux_7fdf80((int)CONCAT31((int3)((ulong)uVar1 >> 8),uStack_3));
  local_2 = (undefined1)in_W1W0;
  aux_7fdf80((int)CONCAT31((int3)((ulong)uVar1 >> 8),local_2));
  return;
}


// @rom:7fdfc6

/* WARNING: Removing unreachable block (rom,0x7fdfe8) */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

void aux_7fdfc6(void)

{
                    /* WARNING: Do nothing block with infinite loop */
  do {
  } while( true );
}


// @rom:7fdff8

/* WARNING: Removing unreachable block (rom,0x7fe080) */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

void FUN_rom_7fdff8(undefined2 *param_1)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  undefined2 *local_2;
  uint local_4;
  
  local_2 = param_1;
  for (local_4 = 0; (int)local_4 < 0x100; local_4 = local_4 + 2) {
    uVar2 = *local_2;
    puVar1 = local_2 + 1;
    local_2 = local_2 + 2;
    *(undefined2 *)((uint3)local_4 | 0xfa0000) = uVar2;
    *(undefined2 *)(CONCAT12(0xfa,local_4 + 1) | 1) = *puVar1;
  }
  do {
  } while( true );
}


// @rom:7fe090

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_rom_7fe090(void)

{
  _DAT_ram_0822 = 0;
  _DAT_ram_0824 = 0;
  _DAT_ram_0826 = 0;
  _DAT_ram_0828 = 0;
  _DAT_ram_082a = 0;
  _DAT_ram_082c = 0;
  _DAT_ram_082e = 0;
  _DAT_ram_0830 = 0;
  _DAT_ram_0802 = 0;
  _DAT_ram_0804 = 0;
  _DAT_ram_0806 = 0;
  _DAT_ram_0808 = 0;
  _DAT_ram_080a = 0;
  _DAT_ram_080c = 0;
  _DAT_ram_080e = 0;
  _DAT_ram_0810 = 0;
  _DAT_ram_0748 = 0x15;
  _DAT_ram_0e0e = 0;
  _DAT_ram_0e1e = 0;
  _DAT_ram_0e2e = 0;
  _DAT_ram_0e3e = 0;
  _DAT_ram_0e4e = 0;
  _DAT_ram_0e6e = 0;
  _DAT_ram_06a0 = 0;
  _DAT_ram_06a2 = 0;
  _DAT_ram_06a4 = 0x79;
  _DAT_ram_06a6 = 0;
  _DAT_ram_06a8 = 0;
  _DAT_ram_06aa = 0;
  _DAT_ram_06ac = 0;
  _DAT_ram_06ae = 0;
  _DAT_ram_06b0 = 0;
  _DAT_ram_06b2 = 0;
  _DAT_ram_06b4 = 0;
  _DAT_ram_06b6 = 0;
  _DAT_ram_06b8 = 0;
  _DAT_ram_06ba = 0;
  _DAT_ram_06bc = 0;
  _DAT_ram_06be = 0;
  _DAT_ram_06c0 = 0;
  _DAT_ram_06c2 = 0;
  _DAT_ram_06c4 = 0x13;
  _DAT_ram_06c6 = 0x12;
  _DAT_ram_06c8 = 0;
  _DAT_ram_06ca = 0;
  _DAT_ram_06ce = 0;
  _DAT_ram_06d0 = 0x557f;
  _DAT_ram_06d2 = 0x57;
  _DAT_ram_06d4 = 0;
  _DAT_ram_06d6 = 0;
  _DAT_ram_06d8 = 0;
  _DAT_ram_06da = 0;
  _DAT_ram_06dc = 0;
  _DAT_ram_06de = 0;
  _DAT_ram_06e0 = 0;
  _DAT_ram_06e2 = 0;
  _DAT_ram_06e4 = 0;
  _DAT_ram_06e6 = 0;
  _DAT_ram_06e8 = 0;
  _DAT_ram_06ea = 0;
  _DAT_ram_06ec = 0;
  _DAT_ram_06ee = 0;
  _DAT_ram_06f0 = 0;
  _DAT_ram_06f2 = 0;
  _DAT_ram_06f4 = 0;
  _DAT_ram_06f6 = 0;
  _DAT_ram_0680 = 0;
  _DAT_ram_0682 = 0;
  _DAT_ram_0684 = 0;
  _DAT_ram_0686 = 0;
  _DAT_ram_0688 = 0;
  _DAT_ram_068a = 0;
  _DAT_ram_068c = 0;
  _DAT_ram_068e = 0;
  _DAT_ram_0690 = 3;
  _DAT_ram_0692 = 0;
  _DAT_ram_0696 = 1;
  _DAT_ram_0698 = 0;
  _DAT_ram_069a = 0;
  _DAT_ram_069c = 0;
  _DAT_ram_069e = 0;
  _DAT_ram_0e28 = 0;
  CORCON = 1;
  _DAT_ram_0746 = 0x32;
  DAT_ram_0744 = DAT_ram_0744 & 0x20 | 0x4a;
  _DAT_ram_0e66 = 0x3000;
  _DAT_ram_0e62 = 0x7003;
  _DAT_ram_0e60 = 0x200;
  _DAT_ram_0e56 = 0x3000;
  _DAT_ram_0e52 = 3;
  _DAT_ram_0e50 = 0;
  _DAT_ram_0e12 = 0;
  _DAT_ram_0e10 = 0xf3f;
  _DAT_ram_0e1a = 0xf3f;
  _DAT_ram_0e18 = 0xf3f;
  _DAT_ram_0e32 = 0;
  _DAT_ram_0e30 = 0;
  _DAT_ram_0e36 = 0;
  _DAT_ram_0e22 = 0;
  _DAT_ram_0e20 = 0x1c;
  _DAT_ram_0e2a = 0x18;
  _DAT_ram_0e02 = 1;
  _DAT_ram_0e00 = 0xc;
  _DAT_ram_0e06 = 0;
  _DAT_ram_0e42 = 0;
  _DAT_ram_0e40 = 0;
  _DAT_ram_0320 = 0;
  _DAT_ram_0360 = 0;
  _DAT_ram_0280 = 0;
  _DAT_ram_012c = 0x8008;
  _DAT_ram_0122 = 0;
  _DAT_ram_0124 = 0;
  _DAT_ram_0800 = 0;
  _DAT_ram_0820 = 0;
  _DAT_ram_0110 = _DAT_ram_0110 & 0x7fff | 8;
  return 0x124;
}


// @rom:7fe386

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_rom_7fe386(void)

{
  return;
}


// @rom:7fe3e6

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 aux_7fe3e6(void)

{
  undefined2 local_2;
  
  _DAT_ram_0e52 = _DAT_ram_0e52 | 0x1000;
  local_2 = 0;
  while( true ) {
    if (9 < local_2) break;
    _DAT_ram_0e54 = _DAT_ram_0e54 & 0xdfff;
    FUN_rom_7fe386(0x1a,0);
    _DAT_ram_0e54 = _DAT_ram_0e54 | 0x2000;
    FUN_rom_7fe386(0x1a,0);
    local_2 = local_2 + 1;
  }
  return 9;
}


// @rom:7fe40c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

bool FUN_rom_7fe40c(byte param_1)

{
  uint uVar1;
  uint local_4;
  
  for (local_4 = 7; -1 < (int)local_4; local_4 = local_4 - 1) {
    _DAT_ram_0e54 = _DAT_ram_0e54 & 0xdfff;
    if (((int)(uint)param_1 >> (local_4 & 0x1f) & 1U) == 0) {
      _DAT_ram_0e52 = _DAT_ram_0e52 & 0xefff;
    }
    else {
      _DAT_ram_0e52 = _DAT_ram_0e52 | 0x1000;
    }
    FUN_rom_7fe386(0x1a,0);
    _DAT_ram_0e54 = _DAT_ram_0e54 | 0x2000;
    FUN_rom_7fe386(0x1a,0);
  }
  _DAT_ram_0e54 = _DAT_ram_0e54 & 0xdfff;
  _DAT_ram_0e52 = _DAT_ram_0e52 | 0x1000;
  FUN_rom_7fe386(0x1a,0);
  _DAT_ram_0e54 = _DAT_ram_0e54 | 0x2000;
  uVar1 = _DAT_ram_0e52 & 0x1000;
  FUN_rom_7fe386(0x1a,0);
  return uVar1 == 0;
}


// @rom:7fe480

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_rom_7fe480(int param_1)

{
  byte bVar1;
  
  bVar1 = DAT_ram_12f2;
  if (param_1 != 0) {
    bVar1 = DAT_ram_12f2 | 1;
  }
  _DAT_ram_0e54 = _DAT_ram_0e54 & 0xdfff;
  _DAT_ram_0e52 = _DAT_ram_0e52 | 0x1000;
  FUN_rom_7fe386(0x1a,0);
  _DAT_ram_0e54 = _DAT_ram_0e54 | 0x2000;
  FUN_rom_7fe386(0x1a,0);
  _DAT_ram_0e52 = _DAT_ram_0e52 & 0xefff;
  FUN_rom_7fe386(0x1a,0);
  FUN_rom_7fe40c(bVar1);
  return;
}


// @rom:7fe4c4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

byte FUN_rom_7fe4c4(int param_1)

{
  undefined1 local_2;
  undefined2 local_4;
  
  local_2 = 0;
  for (local_4 = 7; -1 < (int)local_4; local_4 = local_4 - 1) {
    _DAT_ram_0e54 = _DAT_ram_0e54 & 0xdfff;
    _DAT_ram_0e52 = _DAT_ram_0e52 | 0x1000;
    FUN_rom_7fe386(0x1a,0);
    _DAT_ram_0e54 = _DAT_ram_0e54 | 0x2000;
    if ((_DAT_ram_0e52 & 0x1000) != 0) {
      local_2 = (byte)(1 << (local_4 & 0x1f)) | local_2;
    }
    FUN_rom_7fe386(0x1a,0);
  }
  _DAT_ram_0e54 = _DAT_ram_0e54 & 0xdfff;
  if (param_1 == 0) {
    _DAT_ram_0e52 = _DAT_ram_0e52 | 0x1000;
  }
  else {
    _DAT_ram_0e52 = _DAT_ram_0e52 & 0xefff;
  }
  FUN_rom_7fe386(0x1a,0);
  _DAT_ram_0e54 = _DAT_ram_0e54 | 0x2000;
  FUN_rom_7fe386(0x1a,0);
  return local_2;
}


// @rom:7fe53a

uint FUN_rom_7fe53a(undefined1 param_1,undefined1 param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = FUN_rom_7fe480(0);
  uVar2 = FUN_rom_7fe40c(param_1);
  uVar3 = FUN_rom_7fe40c(param_2);
  return uVar3 | uVar2 | uVar1;
}


// @rom:7fe55c

uint FUN_rom_7fe55c(undefined1 param_1,undefined1 *param_2)

{
  undefined1 uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar2 = FUN_rom_7fe480(0);
  uVar3 = FUN_rom_7fe40c(param_1);
  uVar4 = FUN_rom_7fe480(1);
  uVar1 = FUN_rom_7fe4c4(0);
  *param_2 = uVar1;
  return uVar4 | uVar3 | uVar2;
}


// @rom:7fe584

void aux_7fe584(int param_1)

{
  undefined1 local_4;
  
  if (param_1 == 0) {
    local_4 = 0x20;
  }
  else {
    local_4 = 0x80;
  }
  FUN_rom_7fe53a(0xb1,local_4);
  return;
}


// @rom:7fe5a0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 FUN_rom_7fe5a0(void)

{
  undefined1 extraout_var;
  byte bVar1;
  uint local_4;
  char local_6 [4];
  ulong local_a;
  
  bVar1 = 1;
  _DAT_ram_0644 = 0;
  local_4 = 0;
  while( true ) {
    if (1 < local_4) {
      return 1;
    }
    DAT_ram_12f2 = *(undefined1 *)(local_4 + 0x1284);
    local_a = (ulong)bVar1 | 0x7fe5be;
    bVar1 = 0;
    FUN_rom_7fe53a(CONCAT11((char)(local_4 + 0x1284 >> 8),3),CONCAT11((char)(local_4 >> 8),0xc2));
    local_a = (ulong)bVar1 | 0x7fe5c6;
    bVar1 = 0;
    FUN_rom_7fe55c(CONCAT11(extraout_var,3),local_6);
    if (local_6[0] == -0x3e) break;
    local_4 = local_4 + 1;
  }
  _DAT_ram_0644 = ~(uint)*(byte *)(local_4 + 0x1284) << 8 | (uint)*(byte *)(local_4 + 0x1284);
  return 0;
}


// @rom:7fe60c

undefined4 FUN_rom_7fe60c(void)

{
  undefined1 *puVar1;
  undefined2 local_2;
  
  FUN_rom_7fe5a0();
  local_2 = 0;
  while( true ) {
    if (0x35 < local_2) break;
    puVar1 = (undefined1 *)(local_2 * 2 + 0x1286);
    FUN_rom_7fe53a(CONCAT11((char)((uint)puVar1 >> 8),*puVar1),
                   CONCAT11((char)(local_2 * 2 >> 8),*(undefined1 *)(local_2 * 2 + 0x1287)));
    local_2 = local_2 + 1;
  }
  return CONCAT22(local_2,0x35);
}


// @rom:7fe69a

ulong FUN_rom_7fe69a(undefined2 param_1,uint param_2)

{
  uint3 uVar1;
  uint3 uVar2;
  undefined2 uVar3;
  
  uRam0054 = param_1;
  uVar3 = uRam0054;
  uRam0054._0_1_ = (byte)param_1;
  uVar1 = (uint3)(byte)uRam0054;
  uVar2 = CONCAT12((byte)uRam0054,param_2);
  uRam0054 = uVar3;
  return (ulong)CONCAT12(*(undefined1 *)(uVar2 | 1),
                         *(undefined2 *)(uVar1 << 0x10 | (uint3)param_2 & 0xfffffe));
}


// @rom:7fe6a2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec_210(void)

{
  _DAT_ram_08c2 = _DAT_ram_08c2 & 0x7fff;
  vec_210();
  return;
}


// @rom:7fe6aa

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_rom_7fe6aa(void)

{
  _DAT_ram_08c2 = _DAT_ram_08c2 & 0x7fff;
  PC = 0;
  vec_210();
  return;
}


