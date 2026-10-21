// ==== CombineMemberInfo @ 10022a128 ====

/* DlgGuildList::CombineMemberInfo() */

void __thiscall DlgGuildList::CombineMemberInfo(DlgGuildList *this)

{
  DlgGuildList *pDVar1;
  DlgGuildList *this_00;
  string *psVar2;
  long lVar3;
  DlgGuildList *pDVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  
  if (0 < *(int *)(this + 0x6448)) {
    lVar3 = 0;
    this_00 = this + 0x2c8;
    pDVar4 = this + 0x5548;
    do {
      pDVar1 = pDVar4;
      if (*(int *)(this + 0x6450) <= lVar3) {
        pDVar1 = this + (ulong)(uint)((int)lVar3 - *(int *)(this + 0x6450)) * 8 + 0x5cc8;
      }
      psVar2 = *(string **)pDVar1;
      std::string::operator=((string *)this_00,psVar2);
      std::string::operator=((string *)(this_00 + 0x18),psVar2 + 0x18);
      uVar6 = *(undefined8 *)(psVar2 + 0x38);
      uVar5 = *(undefined8 *)(psVar2 + 0x30);
      uVar8 = *(undefined8 *)(psVar2 + 0x48);
      uVar7 = *(undefined8 *)(psVar2 + 0x40);
      *(undefined4 *)(this_00 + 0x50) = *(undefined4 *)(psVar2 + 0x50);
      *(undefined8 *)(this_00 + 0x38) = uVar6;
      *(undefined8 *)(this_00 + 0x30) = uVar5;
      *(undefined8 *)(this_00 + 0x48) = uVar8;
      *(undefined8 *)(this_00 + 0x40) = uVar7;
      lVar3 = lVar3 + 1;
      this_00 = this_00 + 0x58;
      pDVar4 = pDVar4 + 8;
    } while (lVar3 < *(int *)(this + 0x6448));
  }
  return;
}
