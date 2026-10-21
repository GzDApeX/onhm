// ==== Update @ 100285f88 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgPVPBattleResult::Update(int) */

void DlgPVPBattleResult::Update(int param_1)

{
  undefined *puVar1;
  char *pcVar2;
  undefined8 in_x6;
  undefined8 in_x7;
  ulong uVar3;
  undefined1 *puVar4;
  undefined1 local_270;
  undefined7 uStack_26f;
  char local_259;
  char local_258;
  undefined7 uStack_257;
  char local_241;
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
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  long local_38;
  
  puVar1 = PTR_s_instance_100f7db78;
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    if ((int)DAT_100fd75d8 < 0) {
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
        BaseMenu::SetSWFText
                  ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),
                   *(undefined8 *)((ulong)(uint)param_1 + 0x4f0),"",0,0,0);
        return;
      }
      goto LAB_10028617c;
    }
    if (DAT_100fd75d8 >> 4 < 0x753) {
      local_241 = '\0';
      local_258 = '\0';
      local_259 = '\0';
      local_270 = 0;
      uStack_58 = 0;
      local_60 = 0;
      uStack_48 = 0;
      uStack_50 = 0;
      uStack_78 = 0;
      local_80 = 0;
      uStack_68 = 0;
      uStack_70 = 0;
      uStack_98 = 0;
      local_a0 = 0;
      uStack_88 = 0;
      uStack_90 = 0;
      uStack_b8 = 0;
      local_c0 = 0;
      uStack_a8 = 0;
      uStack_b0 = 0;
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
      uVar3 = (ulong)(30000 - DAT_100fd75d8) / 1000;
      uStack_238 = 0;
      local_240 = 0;
      uStack_228 = 0;
      uStack_230 = 0;
      _sprintf((char *)&local_240,"%d");
      std::string::assign(&local_258);
      GetHtmlStringNew(&local_258,&local_270,0xffffffff,0,_DAT_100fead64,0,in_x6,in_x7,uVar3);
      pcVar2 = (char *)CStringManager::GetString(0x438);
      puVar4 = (undefined1 *)CONCAT71(uStack_26f,local_270);
      if (-1 < local_259) {
        puVar4 = &local_270;
      }
      _sprintf((char *)&local_240,pcVar2);
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)((ulong)(uint)param_1 + 0x4f0),
                 &local_240,DAT_100feadb8,0,0,in_x6,in_x7,puVar4);
      if (local_259 < '\0') {
        operator_delete((void *)CONCAT71(uStack_26f,local_270));
      }
      if (local_241 < '\0') {
        operator_delete((void *)CONCAT71(uStack_257,local_258));
      }
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
LAB_10028617c:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
