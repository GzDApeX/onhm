// ==== _GenerateQueryConditionString @ 100380dc0 ====

/* CPageBid::_GenerateQueryConditionString() */

CPageBid * __thiscall CPageBid::_GenerateQueryConditionString(CPageBid *this)

{
  char *pcVar1;
  long lVar2;
  undefined8 *puVar3;
  char cVar4;
  long lVar5;
  char local_c0 [136];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((char)this[0x817] < '\0') {
    **(undefined1 **)(this + 0x800) = 0;
    *(undefined8 *)(this + 0x808) = 0;
  }
  else {
    this[0x800] = (CPageBid)0x0;
    this[0x817] = (CPageBid)0x0;
  }
  local_c0[0x68] = '\0';
  local_c0[0x69] = '\0';
  local_c0[0x6a] = '\0';
  local_c0[0x6b] = '\0';
  local_c0[0x6c] = '\0';
  local_c0[0x6d] = '\0';
  local_c0[0x6e] = '\0';
  local_c0[0x6f] = '\0';
  local_c0[0x60] = '\0';
  local_c0[0x61] = '\0';
  local_c0[0x62] = '\0';
  local_c0[99] = '\0';
  local_c0[100] = '\0';
  local_c0[0x65] = '\0';
  local_c0[0x66] = '\0';
  local_c0[0x67] = '\0';
  local_c0[0x78] = '\0';
  local_c0[0x79] = '\0';
  local_c0[0x7a] = '\0';
  local_c0[0x7b] = '\0';
  local_c0[0x7c] = '\0';
  local_c0[0x7d] = '\0';
  local_c0[0x7e] = '\0';
  local_c0[0x7f] = '\0';
  local_c0[0x70] = '\0';
  local_c0[0x71] = '\0';
  local_c0[0x72] = '\0';
  local_c0[0x73] = '\0';
  local_c0[0x74] = '\0';
  local_c0[0x75] = '\0';
  local_c0[0x76] = '\0';
  local_c0[0x77] = '\0';
  local_c0[0x48] = '\0';
  local_c0[0x49] = '\0';
  local_c0[0x4a] = '\0';
  local_c0[0x4b] = '\0';
  local_c0[0x4c] = '\0';
  local_c0[0x4d] = '\0';
  local_c0[0x4e] = '\0';
  local_c0[0x4f] = '\0';
  local_c0[0x40] = '\0';
  local_c0[0x41] = '\0';
  local_c0[0x42] = '\0';
  local_c0[0x43] = '\0';
  local_c0[0x44] = '\0';
  local_c0[0x45] = '\0';
  local_c0[0x46] = '\0';
  local_c0[0x47] = '\0';
  local_c0[0x58] = '\0';
  local_c0[0x59] = '\0';
  local_c0[0x5a] = '\0';
  local_c0[0x5b] = '\0';
  local_c0[0x5c] = '\0';
  local_c0[0x5d] = '\0';
  local_c0[0x5e] = '\0';
  local_c0[0x5f] = '\0';
  local_c0[0x50] = '\0';
  local_c0[0x51] = '\0';
  local_c0[0x52] = '\0';
  local_c0[0x53] = '\0';
  local_c0[0x54] = '\0';
  local_c0[0x55] = '\0';
  local_c0[0x56] = '\0';
  local_c0[0x57] = '\0';
  local_c0[0x28] = '\0';
  local_c0[0x29] = '\0';
  local_c0[0x2a] = '\0';
  local_c0[0x2b] = '\0';
  local_c0[0x2c] = '\0';
  local_c0[0x2d] = '\0';
  local_c0[0x2e] = '\0';
  local_c0[0x2f] = '\0';
  local_c0[0x20] = '\0';
  local_c0[0x21] = '\0';
  local_c0[0x22] = '\0';
  local_c0[0x23] = '\0';
  local_c0[0x24] = '\0';
  local_c0[0x25] = '\0';
  local_c0[0x26] = '\0';
  local_c0[0x27] = '\0';
  local_c0[0x38] = '\0';
  local_c0[0x39] = '\0';
  local_c0[0x3a] = '\0';
  local_c0[0x3b] = '\0';
  local_c0[0x3c] = '\0';
  local_c0[0x3d] = '\0';
  local_c0[0x3e] = '\0';
  local_c0[0x3f] = '\0';
  local_c0[0x30] = '\0';
  local_c0[0x31] = '\0';
  local_c0[0x32] = '\0';
  local_c0[0x33] = '\0';
  local_c0[0x34] = '\0';
  local_c0[0x35] = '\0';
  local_c0[0x36] = '\0';
  local_c0[0x37] = '\0';
  local_c0[8] = '\0';
  local_c0[9] = '\0';
  local_c0[10] = '\0';
  local_c0[0xb] = '\0';
  local_c0[0xc] = '\0';
  local_c0[0xd] = '\0';
  local_c0[0xe] = '\0';
  local_c0[0xf] = '\0';
  local_c0[0] = '\0';
  local_c0[1] = '\0';
  local_c0[2] = '\0';
  local_c0[3] = '\0';
  local_c0[4] = '\0';
  local_c0[5] = '\0';
  local_c0[6] = '\0';
  local_c0[7] = '\0';
  local_c0[0x18] = '\0';
  local_c0[0x19] = '\0';
  local_c0[0x1a] = '\0';
  local_c0[0x1b] = '\0';
  local_c0[0x1c] = '\0';
  local_c0[0x1d] = '\0';
  local_c0[0x1e] = '\0';
  local_c0[0x1f] = '\0';
  local_c0[0x10] = '\0';
  local_c0[0x11] = '\0';
  local_c0[0x12] = '\0';
  local_c0[0x13] = '\0';
  local_c0[0x14] = '\0';
  local_c0[0x15] = '\0';
  local_c0[0x16] = '\0';
  local_c0[0x17] = '\0';
  if (0 < *(int *)(this + 0x7e0)) {
    _sprintf(local_c0," %s >= %d ");
    std::string::assign((char *)(this + 0x800));
  }
  if ((0 < *(int *)(this + 0x7e4)) && (*(int *)(this + 0x7e0) < *(int *)(this + 0x7e4))) {
    lVar5 = (long)(char)this[0x817];
    if (lVar5 < 0) {
      lVar5 = *(long *)(this + 0x808);
    }
    pcVar1 = " %s <= %d ";
    if (lVar5 != 0) {
      pcVar1 = " AND %s <= %d ";
    }
    _sprintf(local_c0,pcVar1);
    std::string::append((char *)(this + 0x800));
  }
  if (0 < *(int *)(this + 0xad8)) {
    MenuUI::CBidQualityData::GetData((CBidQualityData *)(this + 0xab8),*(int *)(this + 0xad8));
    lVar5 = (long)(char)this[0x817];
    if (lVar5 < 0) {
      lVar5 = *(long *)(this + 0x808);
    }
    pcVar1 = " %s = %d ";
    if (lVar5 != 0) {
      pcVar1 = " AND %s = %d ";
    }
    _sprintf(local_c0,pcVar1);
    std::string::append((char *)(this + 0x800));
  }
  if (*(int *)(this + 0xda8) < 1) goto LAB_100381008;
  lVar5 = MenuUI::CBidTypeData::GetData((CBidTypeData *)(this + 0xd88),*(int *)(this + 0xda8));
  lVar2 = MenuUI::CBidSubTypeData::GetData
                    ((CBidSubTypeData *)(this + 0x1058),*(int *)(this + 0x1180));
  cVar4 = *(char *)(lVar2 + 0x9f);
  if (cVar4 < '\0') {
    if (*(long *)(lVar2 + 0x90) == 0) goto LAB_100380f74;
LAB_100380f44:
    if ((char)this[0x817] < '\0') {
      if (*(long *)(this + 0x808) != 0) goto LAB_100380f54;
    }
    else if (this[0x817] != (CPageBid)0x0) {
LAB_100380f54:
      std::string::append((char *)(this + 0x800));
      cVar4 = *(char *)(lVar2 + 0x9f);
    }
    puVar3 = *(undefined8 **)(lVar2 + 0x88);
    if (-1 < cVar4) {
      puVar3 = (undefined8 *)(lVar2 + 0x88);
    }
  }
  else {
    if (cVar4 != '\0') goto LAB_100380f44;
LAB_100380f74:
    cVar4 = *(char *)(lVar5 + 0x9f);
    if (cVar4 < '\0') {
      if (*(long *)(lVar5 + 0x90) == 0) goto LAB_100381008;
    }
    else if (cVar4 == '\0') goto LAB_100381008;
    if ((char)this[0x817] < '\0') {
      if (*(long *)(this + 0x808) != 0) goto LAB_100380fc4;
    }
    else if (this[0x817] != (CPageBid)0x0) {
LAB_100380fc4:
      std::string::append((char *)(this + 0x800));
      cVar4 = *(char *)(lVar5 + 0x9f);
    }
    puVar3 = *(undefined8 **)(lVar5 + 0x88);
    if (-1 < cVar4) {
      puVar3 = (undefined8 *)(lVar5 + 0x88);
    }
  }
  std::string::append((char *)(this + 0x800),(ulong)puVar3);
LAB_100381008:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return this + 0x800;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
