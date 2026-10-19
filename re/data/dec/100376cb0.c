// ==== SetAuction @ 100376cb0 ====

/* CPageAuction::SetAuction(Item*) */

void __thiscall CPageAuction::SetAuction(CPageAuction *this,Item *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined *puVar3;
  int iVar4;
  char *pcVar5;
  undefined4 *puVar6;
  undefined8 in_x6;
  undefined8 in_x7;
  undefined8 uVar7;
  undefined8 uVar8;
  ulong uVar9;
  long lVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  char local_e0 [136];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_1 != (Item *)0x0) {
    iVar4 = Item::IsBinded(param_1);
    if (iVar4 != 0) {
      ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      pcVar5 = (char *)CStringManager::GetString(0x206f);
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
        Hero::ReportError(pcVar5,0);
        return;
      }
      goto LAB_100376edc;
    }
    uVar1 = *(uint *)(*(long *)(param_1 + 0x18) + 0xc);
    uVar9 = (ulong)uVar1;
    Object::operator=((Object *)(this + 0x488),(Object *)param_1);
    uVar7 = *(undefined8 *)(param_1 + 0x30);
    uVar8 = *(undefined8 *)(param_1 + 0x20);
    *(undefined8 *)(this + 0x4b0) = *(undefined8 *)(param_1 + 0x28);
    *(undefined8 *)(this + 0x4a8) = uVar8;
    *(undefined8 *)(this + 0x4b8) = uVar7;
    std::string::operator=((string *)(this + 0x4c0),(string *)(param_1 + 0x38));
    uVar8 = *(undefined8 *)(param_1 + 0x58);
    uVar7 = *(undefined8 *)(param_1 + 0x50);
    uVar11 = *(undefined8 *)(param_1 + 0x60);
    uVar13 = *(undefined8 *)(param_1 + 0x78);
    uVar12 = *(undefined8 *)(param_1 + 0x70);
    *(undefined8 *)(this + 0x4f0) = *(undefined8 *)(param_1 + 0x68);
    *(undefined8 *)(this + 0x4e8) = uVar11;
    *(undefined8 *)(this + 0x500) = uVar13;
    *(undefined8 *)(this + 0x4f8) = uVar12;
    *(undefined8 *)(this + 0x4e0) = uVar8;
    *(undefined8 *)(this + 0x4d8) = uVar7;
    uVar8 = *(undefined8 *)(param_1 + 0x88);
    uVar7 = *(undefined8 *)(param_1 + 0x80);
    uVar12 = *(undefined8 *)(param_1 + 0x98);
    uVar11 = *(undefined8 *)(param_1 + 0x90);
    uVar13 = *(undefined8 *)(param_1 + 0xa0);
    uVar15 = *(undefined8 *)(param_1 + 0xb8);
    uVar14 = *(undefined8 *)(param_1 + 0xb0);
    *(undefined8 *)(this + 0x530) = *(undefined8 *)(param_1 + 0xa8);
    *(undefined8 *)(this + 0x528) = uVar13;
    *(undefined8 *)(this + 0x540) = uVar15;
    *(undefined8 *)(this + 0x538) = uVar14;
    *(undefined8 *)(this + 0x510) = uVar8;
    *(undefined8 *)(this + 0x508) = uVar7;
    *(undefined8 *)(this + 0x520) = uVar12;
    *(undefined8 *)(this + 0x518) = uVar11;
    uVar8 = *(undefined8 *)(param_1 + 200);
    uVar7 = *(undefined8 *)(param_1 + 0xc0);
    uVar12 = *(undefined8 *)(param_1 + 0xd8);
    uVar11 = *(undefined8 *)(param_1 + 0xd0);
    uVar14 = *(undefined8 *)(param_1 + 0xe8);
    uVar13 = *(undefined8 *)(param_1 + 0xe0);
    uVar15 = *(undefined8 *)(param_1 + 0xec);
    *(undefined8 *)(this + 0x57c) = *(undefined8 *)(param_1 + 0xf4);
    *(undefined8 *)(this + 0x574) = uVar15;
    *(undefined8 *)(this + 0x560) = uVar12;
    *(undefined8 *)(this + 0x558) = uVar11;
    *(undefined8 *)(this + 0x570) = uVar14;
    *(undefined8 *)(this + 0x568) = uVar13;
    *(undefined8 *)(this + 0x550) = uVar8;
    *(undefined8 *)(this + 0x548) = uVar7;
    *(undefined4 *)(this + 0x588) = *(undefined4 *)(param_1 + 0x24);
    *(uint *)(this + 0x58c) = uVar1;
    puVar6 = (undefined4 *)GetQualityColor(*(uint *)(param_1 + 0x34));
    puVar3 = PTR_s_instance_100f7db78;
    uVar2 = *puVar6;
    lVar10 = *(long *)PTR_s_instance_100f7db78;
    uVar8 = *(undefined8 *)(this + 0x260);
    uVar7 = Item::GetName(param_1);
    BaseMenu::SetSWFTextLengthProtect((BaseMenu *)(lVar10 + 8),uVar8,uVar7,uVar2,2);
    if (uVar1 < 2) {
      BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x460),*(undefined8 *)(this + 0x430),"",0,0,0);
      if (*(long *)(this + 0x438) != 0) {
        *(undefined1 *)(*(long *)(this + 0x438) + 0x103) = 0;
      }
    }
    else {
      local_e0[0x68] = '\0';
      local_e0[0x69] = '\0';
      local_e0[0x6a] = '\0';
      local_e0[0x6b] = '\0';
      local_e0[0x6c] = '\0';
      local_e0[0x6d] = '\0';
      local_e0[0x6e] = '\0';
      local_e0[0x6f] = '\0';
      local_e0[0x60] = '\0';
      local_e0[0x61] = '\0';
      local_e0[0x62] = '\0';
      local_e0[99] = '\0';
      local_e0[100] = '\0';
      local_e0[0x65] = '\0';
      local_e0[0x66] = '\0';
      local_e0[0x67] = '\0';
      local_e0[0x78] = '\0';
      local_e0[0x79] = '\0';
      local_e0[0x7a] = '\0';
      local_e0[0x7b] = '\0';
      local_e0[0x7c] = '\0';
      local_e0[0x7d] = '\0';
      local_e0[0x7e] = '\0';
      local_e0[0x7f] = '\0';
      local_e0[0x70] = '\0';
      local_e0[0x71] = '\0';
      local_e0[0x72] = '\0';
      local_e0[0x73] = '\0';
      local_e0[0x74] = '\0';
      local_e0[0x75] = '\0';
      local_e0[0x76] = '\0';
      local_e0[0x77] = '\0';
      local_e0[0x48] = '\0';
      local_e0[0x49] = '\0';
      local_e0[0x4a] = '\0';
      local_e0[0x4b] = '\0';
      local_e0[0x4c] = '\0';
      local_e0[0x4d] = '\0';
      local_e0[0x4e] = '\0';
      local_e0[0x4f] = '\0';
      local_e0[0x40] = '\0';
      local_e0[0x41] = '\0';
      local_e0[0x42] = '\0';
      local_e0[0x43] = '\0';
      local_e0[0x44] = '\0';
      local_e0[0x45] = '\0';
      local_e0[0x46] = '\0';
      local_e0[0x47] = '\0';
      local_e0[0x58] = '\0';
      local_e0[0x59] = '\0';
      local_e0[0x5a] = '\0';
      local_e0[0x5b] = '\0';
      local_e0[0x5c] = '\0';
      local_e0[0x5d] = '\0';
      local_e0[0x5e] = '\0';
      local_e0[0x5f] = '\0';
      local_e0[0x50] = '\0';
      local_e0[0x51] = '\0';
      local_e0[0x52] = '\0';
      local_e0[0x53] = '\0';
      local_e0[0x54] = '\0';
      local_e0[0x55] = '\0';
      local_e0[0x56] = '\0';
      local_e0[0x57] = '\0';
      local_e0[0x28] = '\0';
      local_e0[0x29] = '\0';
      local_e0[0x2a] = '\0';
      local_e0[0x2b] = '\0';
      local_e0[0x2c] = '\0';
      local_e0[0x2d] = '\0';
      local_e0[0x2e] = '\0';
      local_e0[0x2f] = '\0';
      local_e0[0x20] = '\0';
      local_e0[0x21] = '\0';
      local_e0[0x22] = '\0';
      local_e0[0x23] = '\0';
      local_e0[0x24] = '\0';
      local_e0[0x25] = '\0';
      local_e0[0x26] = '\0';
      local_e0[0x27] = '\0';
      local_e0[0x38] = '\0';
      local_e0[0x39] = '\0';
      local_e0[0x3a] = '\0';
      local_e0[0x3b] = '\0';
      local_e0[0x3c] = '\0';
      local_e0[0x3d] = '\0';
      local_e0[0x3e] = '\0';
      local_e0[0x3f] = '\0';
      local_e0[0x30] = '\0';
      local_e0[0x31] = '\0';
      local_e0[0x32] = '\0';
      local_e0[0x33] = '\0';
      local_e0[0x34] = '\0';
      local_e0[0x35] = '\0';
      local_e0[0x36] = '\0';
      local_e0[0x37] = '\0';
      local_e0[8] = '\0';
      local_e0[9] = '\0';
      local_e0[10] = '\0';
      local_e0[0xb] = '\0';
      local_e0[0xc] = '\0';
      local_e0[0xd] = '\0';
      local_e0[0xe] = '\0';
      local_e0[0xf] = '\0';
      local_e0[0] = '\0';
      local_e0[1] = '\0';
      local_e0[2] = '\0';
      local_e0[3] = '\0';
      local_e0[4] = '\0';
      local_e0[5] = '\0';
      local_e0[6] = '\0';
      local_e0[7] = '\0';
      local_e0[0x18] = '\0';
      local_e0[0x19] = '\0';
      local_e0[0x1a] = '\0';
      local_e0[0x1b] = '\0';
      local_e0[0x1c] = '\0';
      local_e0[0x1d] = '\0';
      local_e0[0x1e] = '\0';
      local_e0[0x1f] = '\0';
      local_e0[0x10] = '\0';
      local_e0[0x11] = '\0';
      local_e0[0x12] = '\0';
      local_e0[0x13] = '\0';
      local_e0[0x14] = '\0';
      local_e0[0x15] = '\0';
      local_e0[0x16] = '\0';
      local_e0[0x17] = '\0';
      _snprintf(local_e0,0x80,"%u");
      BaseMenu::SetSWFText
                (*(BaseMenu **)(this + 0x460),*(undefined8 *)(this + 0x430),local_e0,0,0,0,in_x6,
                 in_x7,uVar9);
      if (*(long *)(this + 0x438) != 0) {
        *(undefined1 *)(*(long *)(this + 0x438) + 0x103) = 1;
      }
    }
    AUCTION::CAuctionCategory::GetCategoryByItem
              ((CAuctionCategory *)(*(long *)(*(long *)puVar3 + 0x448) + 0x2e8),param_1,
               (uint *)(this + 0x5a4),(uint *)(this + 0x5a8));
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
LAB_100376edc:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
