// ==== _ShowCombinedMsg @ 10032df68 ====

/* CGemCombined::_ShowCombinedMsg() */

void __thiscall CGemCombined::_ShowCombinedMsg(CGemCombined *this)

{
  bool bVar1;
  long lVar2;
  char *pcVar3;
  CTableCache *pCVar4;
  ulong uVar5;
  DlgGemEmbedMsg *this_00;
  CallbackFuncBase *pCVar6;
  Item *this_01;
  ItemPrototype aIStack_4c0 [392];
  void *local_338;
  char local_321;
  void *local_310;
  char local_2f9;
  void *local_2d0;
  char local_2b9;
  void *local_2a8;
  char local_291;
  void *local_290;
  void *local_288;
  undefined8 local_250;
  undefined8 uStack_248;
  undefined8 local_240;
  undefined8 uStack_238;
  undefined8 uStack_230;
  undefined8 uStack_228;
  undefined8 local_220;
  undefined8 uStack_218;
  undefined8 uStack_210;
  undefined8 uStack_208;
  undefined8 local_200;
  undefined8 uStack_1f8;
  undefined8 uStack_1f0;
  undefined8 uStack_1e8;
  undefined8 local_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  undefined8 uStack_1c8;
  undefined8 local_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  undefined8 uStack_1a8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 uStack_58;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  this_00 = *(DlgGemEmbedMsg **)(*(long *)PTR_s_instance_100f7db78 + 0x5a8);
  if (this_00 == (DlgGemEmbedMsg *)0x0) goto LAB_10032e12c;
  uStack_58 = 0;
  local_60 = 0;
  uStack_68 = 0;
  local_70 = 0;
  uStack_78 = 0;
  local_80 = 0;
  uStack_88 = 0;
  local_90 = 0;
  uStack_98 = 0;
  local_a0 = 0;
  uStack_a8 = 0;
  local_b0 = 0;
  uStack_b8 = 0;
  local_c0 = 0;
  uStack_d8 = 0;
  local_e0 = 0;
  uStack_c8 = 0;
  uStack_d0 = 0;
  uStack_f8 = 0;
  local_100 = 0;
  uStack_e8 = 0;
  uStack_f0 = 0;
  uStack_118 = 0;
  local_120 = 0;
  uStack_108 = 0;
  uStack_110 = 0;
  uStack_138 = 0;
  local_140 = 0;
  uStack_128 = 0;
  uStack_130 = 0;
  uStack_158 = 0;
  local_160 = 0;
  uStack_148 = 0;
  uStack_150 = 0;
  uStack_178 = 0;
  local_180 = 0;
  uStack_168 = 0;
  uStack_170 = 0;
  uStack_198 = 0;
  local_1a0 = 0;
  uStack_188 = 0;
  uStack_190 = 0;
  uStack_1b8 = 0;
  local_1c0 = 0;
  uStack_1a8 = 0;
  uStack_1b0 = 0;
  uStack_1d8 = 0;
  local_1e0 = 0;
  uStack_1c8 = 0;
  uStack_1d0 = 0;
  uStack_1f8 = 0;
  local_200 = 0;
  uStack_1e8 = 0;
  uStack_1f0 = 0;
  uStack_218 = 0;
  local_220 = 0;
  uStack_208 = 0;
  uStack_210 = 0;
  uStack_238 = 0;
  local_240 = 0;
  uStack_228 = 0;
  uStack_230 = 0;
  uStack_248 = 0;
  local_250 = 0;
  lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (*(uint *)(this + 0x1b8) < 0x1d1) {
    this_01 = *(Item **)(*(long *)(lVar2 + 0x8900) + (ulong)*(uint *)(this + 0x1b8) * 8 + 0x70);
  }
  else {
    this_01 = (Item *)0x0;
  }
  pcVar3 = (char *)CStringManager::GetString(0x20cd);
  _snprintf((char *)&uStack_150,0xff,pcVar3);
  pcVar3 = (char *)CStringManager::GetString(0x20cc);
  _snprintf((char *)&local_250,0xff,pcVar3);
  if (((this_01 == (Item *)0x0) || (lVar2 = Item::GetProto(this_01), lVar2 == 0)) ||
     (*(int *)(lVar2 + 4) != 3)) {
    pCVar6 = (CallbackFuncBase *)0x0;
  }
  else {
    pCVar4 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    ItemPrototype::ItemPrototype(aIStack_4c0);
    uVar5 = (**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,*(undefined4 *)(lVar2 + 0x210),aIStack_4c0)
    ;
    if ((uVar5 & 1) == 0) {
LAB_10032e0f8:
      pCVar6 = (CallbackFuncBase *)0x0;
      bVar1 = true;
    }
    else {
      pcVar3 = (char *)CStringManager::GetString(0x20cb);
      _snprintf((char *)&uStack_150,0xff,pcVar3);
      pcVar3 = (char *)CStringManager::GetString(0x20ca);
      _snprintf((char *)&local_250,0xff,pcVar3);
      if (*(uint *)(*(long *)(this_01 + 0x18) + 0xc) < 3) goto LAB_10032e0f8;
      Item::LoadFromItemProto(*(Item **)(this + 0x1c0),aIStack_4c0);
      pCVar6 = operator_new(0x20);
      *(undefined ***)pCVar6 = &PTR_FUN_100e8f048;
      *(code **)(pCVar6 + 8) = MsgBoxCallback;
      *(undefined8 *)(pCVar6 + 0x10) = 0;
      *(CGemCombined **)(pCVar6 + 0x18) = this;
      pcVar3 = (char *)CStringManager::GetString(0x7ab);
      Item::GetName(this_01);
      Item::GetName(*(Item **)(this + 0x1c0));
      _sprintf((char *)&uStack_150,pcVar3);
      pcVar3 = (char *)CStringManager::GetString(0x79f);
      DlgGemEmbedMsg::ShowMsg
                (this_00,pCVar6,pcVar3,(char *)&uStack_150,true,*(Item **)(this + 0x1c0),(Item *)0x0
                 ,false);
      bVar1 = false;
    }
    if (local_290 != (void *)0x0) {
      local_288 = local_290;
      operator_delete(local_290);
    }
    if (local_291 < '\0') {
      operator_delete(local_2a8);
    }
    if (local_2b9 < '\0') {
      operator_delete(local_2d0);
    }
    if (local_2f9 < '\0') {
      operator_delete(local_310);
    }
    if (local_321 < '\0') {
      operator_delete(local_338);
    }
    if (!bVar1) goto LAB_10032e12c;
  }
  DlgGemEmbedMsg::ShowMsg
            (this_00,pCVar6,(char *)&local_250,(char *)&uStack_150,true,(Item *)0x0,(Item *)0x0,
             false);
LAB_10032e12c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
