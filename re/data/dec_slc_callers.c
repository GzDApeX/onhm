// refs to 0x100255e38:
//   from Entry Point  (no fn)
//   from 10118ecc8  (no fn)
//   from 100255a20  in PollWin32AuthLogin @ 10025583c
//   from 100202a78  in Update @ 100202828
//   from 10025aa44  in HandleAuthLoginResult @ 10025a920

// ==== PollWin32AuthLogin @ 10025583c ====

/* WARNING: Type propagation algorithm not settling */
/* DlgLogin::PollWin32AuthLogin() */

void DlgLogin::PollWin32AuthLogin(void)

{
  uint uVar1;
  undefined8 uVar2;
  undefined *puVar3;
  undefined *puVar4;
  bool bVar5;
  int iVar6;
  DlgLogin *in_x0;
  ulong uVar7;
  CallbackFuncBase *pCVar8;
  char *pcVar9;
  char *in_x2;
  void *local_1a0 [2];
  char local_189;
  void *local_188;
  char local_171;
  void *local_170;
  char local_159;
  void *local_158;
  char local_141;
  undefined8 local_138;
  undefined8 uStack_130;
  ushort local_128;
  undefined8 local_120;
  int local_118;
  undefined8 local_110;
  ulong uStack_108;
  ulong local_100;
  undefined8 uStack_f8;
  ulong local_f0;
  ulong uStack_e8;
  undefined2 local_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 *local_48;
  undefined8 local_40;
  undefined8 uStack_38;
  
  local_120 = 0;
  local_118 = 0;
  uStack_d0 = 0;
  local_d8 = 0;
  uStack_c0 = 0;
  uStack_c8 = 0;
  uStack_b0 = 0;
  local_b8 = 0;
  uStack_a0 = 0;
  uStack_a8 = 0;
  uStack_90 = 0;
  local_98 = 0;
  uStack_80 = 0;
  uStack_88 = 0;
  uStack_70 = 0;
  local_78 = 0;
  uStack_60 = 0;
  uStack_68 = 0;
  uStack_50 = 0;
  local_58 = 0;
  local_48 = &local_40;
  local_40 = 0;
  uStack_38 = 0;
  local_138 = 0;
  uStack_130 = 0;
  local_128 = 0;
  uStack_108 = 0;
  local_110 = 0;
  uStack_f8 = 0;
  local_100 = 0;
  uStack_e8 = 0;
  local_f0 = 0;
  local_e0 = 0;
  FUN_100255b58(local_1a0);
  uVar7 = onhm_ios_auth::Poll((EndpointSnapshot *)local_1a0,(Result *)&local_138);
  if (local_141 < '\0') {
    operator_delete(local_158);
  }
  if (local_159 < '\0') {
    operator_delete(local_170);
  }
  if (local_171 < '\0') {
    operator_delete(local_188);
  }
  uVar2 = local_138;
  if (local_189 < '\0') {
    operator_delete(local_1a0[0]);
    uVar2 = local_138;
  }
  local_138 = uVar2;
  if (((((uVar7 & 1) != 0) &&
       (local_138._4_4_ = (int)((ulong)uVar2 >> 0x20),
       bVar5 = local_138._4_4_ == *(int *)(in_x0 + 0x54c), bVar5)) &&
      (in_x0[0x548] == (DlgLogin)0x1)) && (((byte)in_x0[0x54a] & 1) == 0)) {
    local_138._0_4_ = (int)uVar2;
    bVar5 = (int)local_138 == 0;
    if (((bVar5) && (local_118 == 0)) && (((local_128 & 1) != 0 && ((local_128 & 0x100) != 0)))) {
      uVar7 = uStack_108;
      if (-1 < (long)local_100) {
        uVar7 = local_100 >> 0x38;
      }
      if (uVar7 != 0) {
        uVar7 = local_f0;
        if (-1 < (long)uStack_e8) {
          uVar7 = uStack_e8 >> 0x38;
        }
        if ((uVar7 != 0) &&
           (iVar6 = WebSession::AcceptIOSStartupPolicy
                              (*(WebSession **)PTR_s_instance_100f7da58,(map *)&local_48),
           iVar6 != 0)) {
          *(undefined2 *)(in_x0 + 0x548) = 0x100;
          SaveLocalConfig(in_x0);
          LGM::_SaveLocalConfig();
          std::string::operator=((string *)(in_x0 + 0x4e8),(string *)&local_110);
          std::string::operator=((string *)(in_x0 + 0x500),(string *)&uStack_f8);
          in_x0[0x256] = (DlgLogin)0x0;
          pCVar8 = operator_new(0x10);
          *(undefined ***)pCVar8 = &PTR_FUN_100e75ff0;
          *(code **)(pCVar8 + 8) = ReturnToLogin;
          puVar4 = PTR_s_instance_100f7db80;
          DlgConnect::ShowConnect
                    (*(DlgConnect **)(*(long *)PTR_s_instance_100f7db80 + 0x268),pCVar8,0);
          *(undefined1 *)(*(long *)puVar4 + 0x729) = 0;
          StartLoginConnect(in_x0);
          goto LAB_100255b0c;
        }
      }
    }
    if ((char)local_e0 == '\x01') {
      HandleAccountBannedAuthResult((AuthBanResult *)in_x0,(int)&local_138 + 0x58,in_x2);
    }
    else {
      InvalidateRuntimeGameSession((char *)in_x0);
      puVar4 = PTR_s_instance_100f7db80;
      if (*(char **)(*(long *)PTR_s_instance_100f7db80 + 600) != (char *)0x0) {
        InvalidateRuntimeGameSession(*(char **)(*(long *)PTR_s_instance_100f7db80 + 600));
      }
      puVar3 = PTR_s_instance_100f7da70;
      CGameSession::LeaveLobby(*(CGameSession **)PTR_s_instance_100f7da70);
      WebSession::Reset(*(WebSession **)PTR_s_instance_100f7da58);
      (**(code **)(**(long **)puVar3 + 0x20))();
      (**(code **)(**(long **)puVar4 + 0x38))(*(long **)puVar4,3,1);
      pcVar9 = (char *)CStringManager::GetString(0x20f6);
      uVar1 = local_118 - 1;
      if ((uVar1 < 8) && ((0x9fU >> (ulong)(uVar1 & 0x1f) & 1) != 0)) {
        pcVar9 = (char *)CStringManager::GetString(*(int *)(&DAT_100d134d4 + (ulong)uVar1 * 4));
      }
      Game::SetWarning(*(Game **)PTR_s_instance_100f7db88,pcVar9,false,true,0,false);
    }
  }
LAB_100255b0c:
  FUN_10025aab0(&local_138);
  return;
}



// ==== Update @ 100202828 ====

/* DlgConnect::Update(int) */

void __thiscall DlgConnect::Update(DlgConnect *this,int param_1)

{
  ulong uVar1;
  int iVar2;
  ulong uVar3;
  undefined *puVar4;
  int iVar5;
  size_t sVar6;
  undefined8 ***pppuVar7;
  char *pcVar8;
  Game *this_00;
  DlgLogin *this_01;
  undefined8 **local_290 [2];
  char local_279;
  undefined8 **local_278;
  size_t sStack_270;
  undefined8 local_268;
  char local_260 [520];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (((((byte)this[0x28c] & 1) == 0) && (0 < *(int *)(this + 0x284))) &&
     (iVar5 = *(int *)(this + 0x288), *(int *)(this + 0x288) = iVar5 + param_1,
     *(int *)(this + 0x284) <= iVar5 + param_1)) {
    this[0x28c] = (DlgConnect)0x1;
    if (*(long *)(this + 0x260) != 0) {
      *(undefined1 *)(*(long *)(this + 0x260) + 0x103) = 1;
    }
    if (*(long *)(this + 0x268) != 0) {
      *(undefined1 *)(*(long *)(this + 0x268) + 0x103) = 1;
    }
  }
  puVar4 = PTR_s_instance_100f7db80;
  this_01 = *(DlgLogin **)(*(long *)PTR_s_instance_100f7db80 + 600);
  if (this_01 != (DlgLogin *)0x0) {
    iVar5 = DlgLogin::IsLoginAttemptInFlight(this_01);
    if (iVar5 != 0) {
      iVar5 = *(int *)(this + 0x290);
      if (0 < param_1) {
        iVar2 = param_1;
        if (45000 - iVar5 <= param_1) {
          iVar2 = 45000 - iVar5;
        }
        iVar5 = iVar2 + iVar5;
        *(int *)(this + 0x290) = iVar5;
      }
      if (44999 < iVar5) {
        ReturnToLogin((void *)0x0);
        this_00 = *(Game **)PTR_s_instance_100f7db88;
        pcVar8 = (char *)CStringManager::GetString(0x20f2);
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
          Game::SetWarning(this_00,pcVar8,false,true,0,false);
          return;
        }
        goto LAB_100202b38;
      }
    }
    DlgLogin::UpdateCamera((int)this_01);
  }
  local_260[0x1e8] = '\0';
  local_260[0x1e9] = '\0';
  local_260[0x1ea] = '\0';
  local_260[0x1eb] = '\0';
  local_260[0x1ec] = '\0';
  local_260[0x1ed] = '\0';
  local_260[0x1ee] = '\0';
  local_260[0x1ef] = '\0';
  local_260[0x1e0] = '\0';
  local_260[0x1e1] = '\0';
  local_260[0x1e2] = '\0';
  local_260[0x1e3] = '\0';
  local_260[0x1e4] = '\0';
  local_260[0x1e5] = '\0';
  local_260[0x1e6] = '\0';
  local_260[0x1e7] = '\0';
  local_260[0x1f8] = '\0';
  local_260[0x1f9] = '\0';
  local_260[0x1fa] = '\0';
  local_260[0x1fb] = '\0';
  local_260[0x1fc] = '\0';
  local_260[0x1fd] = '\0';
  local_260[0x1fe] = '\0';
  local_260[0x1ff] = '\0';
  local_260[0x1f0] = '\0';
  local_260[0x1f1] = '\0';
  local_260[0x1f2] = '\0';
  local_260[499] = '\0';
  local_260[500] = '\0';
  local_260[0x1f5] = '\0';
  local_260[0x1f6] = '\0';
  local_260[0x1f7] = '\0';
  local_260[0x1c8] = '\0';
  local_260[0x1c9] = '\0';
  local_260[0x1ca] = '\0';
  local_260[0x1cb] = '\0';
  local_260[0x1cc] = '\0';
  local_260[0x1cd] = '\0';
  local_260[0x1ce] = '\0';
  local_260[0x1cf] = '\0';
  local_260[0x1c0] = '\0';
  local_260[0x1c1] = '\0';
  local_260[0x1c2] = '\0';
  local_260[0x1c3] = '\0';
  local_260[0x1c4] = '\0';
  local_260[0x1c5] = '\0';
  local_260[0x1c6] = '\0';
  local_260[0x1c7] = '\0';
  local_260[0x1d8] = '\0';
  local_260[0x1d9] = '\0';
  local_260[0x1da] = '\0';
  local_260[0x1db] = '\0';
  local_260[0x1dc] = '\0';
  local_260[0x1dd] = '\0';
  local_260[0x1de] = '\0';
  local_260[0x1df] = '\0';
  local_260[0x1d0] = '\0';
  local_260[0x1d1] = '\0';
  local_260[0x1d2] = '\0';
  local_260[0x1d3] = '\0';
  local_260[0x1d4] = '\0';
  local_260[0x1d5] = '\0';
  local_260[0x1d6] = '\0';
  local_260[0x1d7] = '\0';
  local_260[0x1a8] = '\0';
  local_260[0x1a9] = '\0';
  local_260[0x1aa] = '\0';
  local_260[0x1ab] = '\0';
  local_260[0x1ac] = '\0';
  local_260[0x1ad] = '\0';
  local_260[0x1ae] = '\0';
  local_260[0x1af] = '\0';
  local_260[0x1a0] = '\0';
  local_260[0x1a1] = '\0';
  local_260[0x1a2] = '\0';
  local_260[0x1a3] = '\0';
  local_260[0x1a4] = '\0';
  local_260[0x1a5] = '\0';
  local_260[0x1a6] = '\0';
  local_260[0x1a7] = '\0';
  local_260[0x1b8] = '\0';
  local_260[0x1b9] = '\0';
  local_260[0x1ba] = '\0';
  local_260[0x1bb] = '\0';
  local_260[0x1bc] = '\0';
  local_260[0x1bd] = '\0';
  local_260[0x1be] = '\0';
  local_260[0x1bf] = '\0';
  local_260[0x1b0] = '\0';
  local_260[0x1b1] = '\0';
  local_260[0x1b2] = '\0';
  local_260[0x1b3] = '\0';
  local_260[0x1b4] = '\0';
  local_260[0x1b5] = '\0';
  local_260[0x1b6] = '\0';
  local_260[0x1b7] = '\0';
  local_260[0x188] = '\0';
  local_260[0x189] = '\0';
  local_260[0x18a] = '\0';
  local_260[0x18b] = '\0';
  local_260[0x18c] = '\0';
  local_260[0x18d] = '\0';
  local_260[0x18e] = '\0';
  local_260[399] = '\0';
  local_260[0x180] = '\0';
  local_260[0x181] = '\0';
  local_260[0x182] = '\0';
  local_260[0x183] = '\0';
  local_260[0x184] = '\0';
  local_260[0x185] = '\0';
  local_260[0x186] = '\0';
  local_260[0x187] = '\0';
  local_260[0x198] = '\0';
  local_260[0x199] = '\0';
  local_260[0x19a] = '\0';
  local_260[0x19b] = '\0';
  local_260[0x19c] = '\0';
  local_260[0x19d] = '\0';
  local_260[0x19e] = '\0';
  local_260[0x19f] = '\0';
  local_260[400] = '\0';
  local_260[0x191] = '\0';
  local_260[0x192] = '\0';
  local_260[0x193] = '\0';
  local_260[0x194] = '\0';
  local_260[0x195] = '\0';
  local_260[0x196] = '\0';
  local_260[0x197] = '\0';
  local_260[0x168] = '\0';
  local_260[0x169] = '\0';
  local_260[0x16a] = '\0';
  local_260[0x16b] = '\0';
  local_260[0x16c] = '\0';
  local_260[0x16d] = '\0';
  local_260[0x16e] = '\0';
  local_260[0x16f] = '\0';
  local_260[0x160] = '\0';
  local_260[0x161] = '\0';
  local_260[0x162] = '\0';
  local_260[0x163] = '\0';
  local_260[0x164] = '\0';
  local_260[0x165] = '\0';
  local_260[0x166] = '\0';
  local_260[0x167] = '\0';
  local_260[0x178] = '\0';
  local_260[0x179] = '\0';
  local_260[0x17a] = '\0';
  local_260[0x17b] = '\0';
  local_260[0x17c] = '\0';
  local_260[0x17d] = '\0';
  local_260[0x17e] = '\0';
  local_260[0x17f] = '\0';
  local_260[0x170] = '\0';
  local_260[0x171] = '\0';
  local_260[0x172] = '\0';
  local_260[0x173] = '\0';
  local_260[0x174] = '\0';
  local_260[0x175] = '\0';
  local_260[0x176] = '\0';
  local_260[0x177] = '\0';
  local_260[0x148] = '\0';
  local_260[0x149] = '\0';
  local_260[0x14a] = '\0';
  local_260[0x14b] = '\0';
  local_260[0x14c] = '\0';
  local_260[0x14d] = '\0';
  local_260[0x14e] = '\0';
  local_260[0x14f] = '\0';
  local_260[0x140] = '\0';
  local_260[0x141] = '\0';
  local_260[0x142] = '\0';
  local_260[0x143] = '\0';
  local_260[0x144] = '\0';
  local_260[0x145] = '\0';
  local_260[0x146] = '\0';
  local_260[0x147] = '\0';
  local_260[0x158] = '\0';
  local_260[0x159] = '\0';
  local_260[0x15a] = '\0';
  local_260[0x15b] = '\0';
  local_260[0x15c] = '\0';
  local_260[0x15d] = '\0';
  local_260[0x15e] = '\0';
  local_260[0x15f] = '\0';
  local_260[0x150] = '\0';
  local_260[0x151] = '\0';
  local_260[0x152] = '\0';
  local_260[0x153] = '\0';
  local_260[0x154] = '\0';
  local_260[0x155] = '\0';
  local_260[0x156] = '\0';
  local_260[0x157] = '\0';
  local_260[0x128] = '\0';
  local_260[0x129] = '\0';
  local_260[0x12a] = '\0';
  local_260[299] = '\0';
  local_260[300] = '\0';
  local_260[0x12d] = '\0';
  local_260[0x12e] = '\0';
  local_260[0x12f] = '\0';
  local_260[0x120] = '\0';
  local_260[0x121] = '\0';
  local_260[0x122] = '\0';
  local_260[0x123] = '\0';
  local_260[0x124] = '\0';
  local_260[0x125] = '\0';
  local_260[0x126] = '\0';
  local_260[0x127] = '\0';
  local_260[0x138] = '\0';
  local_260[0x139] = '\0';
  local_260[0x13a] = '\0';
  local_260[0x13b] = '\0';
  local_260[0x13c] = '\0';
  local_260[0x13d] = '\0';
  local_260[0x13e] = '\0';
  local_260[0x13f] = '\0';
  local_260[0x130] = '\0';
  local_260[0x131] = '\0';
  local_260[0x132] = '\0';
  local_260[0x133] = '\0';
  local_260[0x134] = '\0';
  local_260[0x135] = '\0';
  local_260[0x136] = '\0';
  local_260[0x137] = '\0';
  local_260[0x108] = '\0';
  local_260[0x109] = '\0';
  local_260[0x10a] = '\0';
  local_260[0x10b] = '\0';
  local_260[0x10c] = '\0';
  local_260[0x10d] = '\0';
  local_260[0x10e] = '\0';
  local_260[0x10f] = '\0';
  local_260[0x100] = '\0';
  local_260[0x101] = '\0';
  local_260[0x102] = '\0';
  local_260[0x103] = '\0';
  local_260[0x104] = '\0';
  local_260[0x105] = '\0';
  local_260[0x106] = '\0';
  local_260[0x107] = '\0';
  local_260[0x118] = '\0';
  local_260[0x119] = '\0';
  local_260[0x11a] = '\0';
  local_260[0x11b] = '\0';
  local_260[0x11c] = '\0';
  local_260[0x11d] = '\0';
  local_260[0x11e] = '\0';
  local_260[0x11f] = '\0';
  local_260[0x110] = '\0';
  local_260[0x111] = '\0';
  local_260[0x112] = '\0';
  local_260[0x113] = '\0';
  local_260[0x114] = '\0';
  local_260[0x115] = '\0';
  local_260[0x116] = '\0';
  local_260[0x117] = '\0';
  local_260[0xe8] = '\0';
  local_260[0xe9] = '\0';
  local_260[0xea] = '\0';
  local_260[0xeb] = '\0';
  local_260[0xec] = '\0';
  local_260[0xed] = '\0';
  local_260[0xee] = '\0';
  local_260[0xef] = '\0';
  local_260[0xe0] = '\0';
  local_260[0xe1] = '\0';
  local_260[0xe2] = '\0';
  local_260[0xe3] = '\0';
  local_260[0xe4] = '\0';
  local_260[0xe5] = '\0';
  local_260[0xe6] = '\0';
  local_260[0xe7] = '\0';
  local_260[0xf8] = '\0';
  local_260[0xf9] = '\0';
  local_260[0xfa] = '\0';
  local_260[0xfb] = '\0';
  local_260[0xfc] = '\0';
  local_260[0xfd] = '\0';
  local_260[0xfe] = '\0';
  local_260[0xff] = '\0';
  local_260[0xf0] = '\0';
  local_260[0xf1] = '\0';
  local_260[0xf2] = '\0';
  local_260[0xf3] = '\0';
  local_260[0xf4] = '\0';
  local_260[0xf5] = '\0';
  local_260[0xf6] = '\0';
  local_260[0xf7] = '\0';
  local_260[200] = '\0';
  local_260[0xc9] = '\0';
  local_260[0xca] = '\0';
  local_260[0xcb] = '\0';
  local_260[0xcc] = '\0';
  local_260[0xcd] = '\0';
  local_260[0xce] = '\0';
  local_260[0xcf] = '\0';
  local_260[0xc0] = '\0';
  local_260[0xc1] = '\0';
  local_260[0xc2] = '\0';
  local_260[0xc3] = '\0';
  local_260[0xc4] = '\0';
  local_260[0xc5] = '\0';
  local_260[0xc6] = '\0';
  local_260[199] = '\0';
  local_260[0xd8] = '\0';
  local_260[0xd9] = '\0';
  local_260[0xda] = '\0';
  local_260[0xdb] = '\0';
  local_260[0xdc] = '\0';
  local_260[0xdd] = '\0';
  local_260[0xde] = '\0';
  local_260[0xdf] = '\0';
  local_260[0xd0] = '\0';
  local_260[0xd1] = '\0';
  local_260[0xd2] = '\0';
  local_260[0xd3] = '\0';
  local_260[0xd4] = '\0';
  local_260[0xd5] = '\0';
  local_260[0xd6] = '\0';
  local_260[0xd7] = '\0';
  local_260[0xa8] = '\0';
  local_260[0xa9] = '\0';
  local_260[0xaa] = '\0';
  local_260[0xab] = '\0';
  local_260[0xac] = '\0';
  local_260[0xad] = '\0';
  local_260[0xae] = '\0';
  local_260[0xaf] = '\0';
  local_260[0xa0] = '\0';
  local_260[0xa1] = '\0';
  local_260[0xa2] = '\0';
  local_260[0xa3] = '\0';
  local_260[0xa4] = '\0';
  local_260[0xa5] = '\0';
  local_260[0xa6] = '\0';
  local_260[0xa7] = '\0';
  local_260[0xb8] = '\0';
  local_260[0xb9] = '\0';
  local_260[0xba] = '\0';
  local_260[0xbb] = '\0';
  local_260[0xbc] = '\0';
  local_260[0xbd] = '\0';
  local_260[0xbe] = '\0';
  local_260[0xbf] = '\0';
  local_260[0xb0] = '\0';
  local_260[0xb1] = '\0';
  local_260[0xb2] = '\0';
  local_260[0xb3] = '\0';
  local_260[0xb4] = '\0';
  local_260[0xb5] = '\0';
  local_260[0xb6] = '\0';
  local_260[0xb7] = '\0';
  local_260[0x88] = '\0';
  local_260[0x89] = '\0';
  local_260[0x8a] = '\0';
  local_260[0x8b] = '\0';
  local_260[0x8c] = '\0';
  local_260[0x8d] = '\0';
  local_260[0x8e] = '\0';
  local_260[0x8f] = '\0';
  local_260[0x80] = '\0';
  local_260[0x81] = '\0';
  local_260[0x82] = '\0';
  local_260[0x83] = '\0';
  local_260[0x84] = '\0';
  local_260[0x85] = '\0';
  local_260[0x86] = '\0';
  local_260[0x87] = '\0';
  local_260[0x98] = '\0';
  local_260[0x99] = '\0';
  local_260[0x9a] = '\0';
  local_260[0x9b] = '\0';
  local_260[0x9c] = '\0';
  local_260[0x9d] = '\0';
  local_260[0x9e] = '\0';
  local_260[0x9f] = '\0';
  local_260[0x90] = '\0';
  local_260[0x91] = '\0';
  local_260[0x92] = '\0';
  local_260[0x93] = '\0';
  local_260[0x94] = '\0';
  local_260[0x95] = '\0';
  local_260[0x96] = '\0';
  local_260[0x97] = '\0';
  local_260[0x68] = '\0';
  local_260[0x69] = '\0';
  local_260[0x6a] = '\0';
  local_260[0x6b] = '\0';
  local_260[0x6c] = '\0';
  local_260[0x6d] = '\0';
  local_260[0x6e] = '\0';
  local_260[0x6f] = '\0';
  local_260[0x60] = '\0';
  local_260[0x61] = '\0';
  local_260[0x62] = '\0';
  local_260[99] = '\0';
  local_260[100] = '\0';
  local_260[0x65] = '\0';
  local_260[0x66] = '\0';
  local_260[0x67] = '\0';
  local_260[0x78] = '\0';
  local_260[0x79] = '\0';
  local_260[0x7a] = '\0';
  local_260[0x7b] = '\0';
  local_260[0x7c] = '\0';
  local_260[0x7d] = '\0';
  local_260[0x7e] = '\0';
  local_260[0x7f] = '\0';
  local_260[0x70] = '\0';
  local_260[0x71] = '\0';
  local_260[0x72] = '\0';
  local_260[0x73] = '\0';
  local_260[0x74] = '\0';
  local_260[0x75] = '\0';
  local_260[0x76] = '\0';
  local_260[0x77] = '\0';
  local_260[0x48] = '\0';
  local_260[0x49] = '\0';
  local_260[0x4a] = '\0';
  local_260[0x4b] = '\0';
  local_260[0x4c] = '\0';
  local_260[0x4d] = '\0';
  local_260[0x4e] = '\0';
  local_260[0x4f] = '\0';
  local_260[0x40] = '\0';
  local_260[0x41] = '\0';
  local_260[0x42] = '\0';
  local_260[0x43] = '\0';
  local_260[0x44] = '\0';
  local_260[0x45] = '\0';
  local_260[0x46] = '\0';
  local_260[0x47] = '\0';
  local_260[0x58] = '\0';
  local_260[0x59] = '\0';
  local_260[0x5a] = '\0';
  local_260[0x5b] = '\0';
  local_260[0x5c] = '\0';
  local_260[0x5d] = '\0';
  local_260[0x5e] = '\0';
  local_260[0x5f] = '\0';
  local_260[0x50] = '\0';
  local_260[0x51] = '\0';
  local_260[0x52] = '\0';
  local_260[0x53] = '\0';
  local_260[0x54] = '\0';
  local_260[0x55] = '\0';
  local_260[0x56] = '\0';
  local_260[0x57] = '\0';
  local_260[0x28] = '\0';
  local_260[0x29] = '\0';
  local_260[0x2a] = '\0';
  local_260[0x2b] = '\0';
  local_260[0x2c] = '\0';
  local_260[0x2d] = '\0';
  local_260[0x2e] = '\0';
  local_260[0x2f] = '\0';
  local_260[0x20] = '\0';
  local_260[0x21] = '\0';
  local_260[0x22] = '\0';
  local_260[0x23] = '\0';
  local_260[0x24] = '\0';
  local_260[0x25] = '\0';
  local_260[0x26] = '\0';
  local_260[0x27] = '\0';
  local_260[0x38] = '\0';
  local_260[0x39] = '\0';
  local_260[0x3a] = '\0';
  local_260[0x3b] = '\0';
  local_260[0x3c] = '\0';
  local_260[0x3d] = '\0';
  local_260[0x3e] = '\0';
  local_260[0x3f] = '\0';
  local_260[0x30] = '\0';
  local_260[0x31] = '\0';
  local_260[0x32] = '\0';
  local_260[0x33] = '\0';
  local_260[0x34] = '\0';
  local_260[0x35] = '\0';
  local_260[0x36] = '\0';
  local_260[0x37] = '\0';
  local_260[8] = '\0';
  local_260[9] = '\0';
  local_260[10] = '\0';
  local_260[0xb] = '\0';
  local_260[0xc] = '\0';
  local_260[0xd] = '\0';
  local_260[0xe] = '\0';
  local_260[0xf] = '\0';
  local_260[0] = '\0';
  local_260[1] = '\0';
  local_260[2] = '\0';
  local_260[3] = '\0';
  local_260[4] = '\0';
  local_260[5] = '\0';
  local_260[6] = '\0';
  local_260[7] = '\0';
  local_260[0x18] = '\0';
  local_260[0x19] = '\0';
  local_260[0x1a] = '\0';
  local_260[0x1b] = '\0';
  local_260[0x1c] = '\0';
  local_260[0x1d] = '\0';
  local_260[0x1e] = '\0';
  local_260[0x1f] = '\0';
  local_260[0x10] = '\0';
  local_260[0x11] = '\0';
  local_260[0x12] = '\0';
  local_260[0x13] = '\0';
  local_260[0x14] = '\0';
  local_260[0x15] = '\0';
  local_260[0x16] = '\0';
  local_260[0x17] = '\0';
  CStringManager::GetString(0x13c);
  _snprintf(local_260,0x200,"%s");
  trimString(local_260,'.');
  sVar6 = _strlen(local_260);
  if (0x7ffffffffffffff6 < sVar6) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar6 < 0x17) {
    local_268 = CONCAT17((char)sVar6,(undefined7)local_268);
    pppuVar7 = &local_278;
  }
  else {
    uVar1 = (sVar6 & 0x7ffffffffffffff8) + 8;
    uVar3 = 0x19;
    if (uVar1 != 0x18) {
      uVar3 = uVar1;
    }
    pppuVar7 = operator_new(uVar3);
    local_268 = uVar3 | 0x8000000000000000;
    local_278 = pppuVar7;
    sStack_270 = sVar6;
  }
  _memcpy(pppuVar7,local_260,sVar6);
  *(undefined1 *)((long)pppuVar7 + sVar6) = 0;
  GetCharPoints(false,param_1);
  pppuVar7 = (undefined8 ***)local_290[0];
  if (-1 < local_279) {
    pppuVar7 = local_290;
  }
  std::string::append((char *)&local_278,(ulong)pppuVar7);
  if (local_279 < '\0') {
    operator_delete(local_290[0]);
  }
  pppuVar7 = (undefined8 ***)local_278;
  if (-1 < (long)local_268) {
    pppuVar7 = &local_278;
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar4 + 8),*(undefined8 *)(this + 0x270),pppuVar7,DAT_100fe6750,
             0,0);
  if (this_01 == (DlgLogin *)0x0) {
    if (((byte)this[0x280] & 1) != 0) {
      this[0x280] = (DlgConnect)0x0;
    }
  }
  else if ((((byte)this_01[0x256] & 1) == 0) && (((byte)this[0x280] & 1) != 0)) {
    this[0x280] = (DlgConnect)0x0;
    DlgLogin::StartLoginConnect(this_01);
  }
  if ((long)local_268 < 0) {
    operator_delete(local_278);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
LAB_100202b38:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== HandleAuthLoginResult @ 10025a920 ====

/* DlgLogin::HandleAuthLoginResult(bool, char const*, char const*, long long, unsigned int,
   AuthBanResult const&, unsigned int) */

void __thiscall
DlgLogin::HandleAuthLoginResult
          (DlgLogin *this,bool param_1,char *param_2,char *param_3,longlong param_4,uint param_5,
          AuthBanResult *param_6,uint param_7)

{
  char *pcVar1;
  void *local_50 [2];
  char local_39;
  void *local_38 [2];
  char local_21;
  
  pcVar1 = (char *)(ulong)param_5;
  if (((param_7 != *(uint *)(this + 0x54c)) || (this[0x548] != (DlgLogin)0x1)) ||
     (((byte)this[0x54a] & 1) != 0)) {
    return;
  }
  if (*param_6 == (AuthBanResult)0x1) {
    HandleAccountBannedAuthResult((AuthBanResult *)this,(uint)param_6,param_2);
    return;
  }
  if ((param_1) || (param_5 != 0x4012)) {
    if ((param_1) || (param_5 == 0)) {
      if ((((param_1) && (param_2 != (char *)0x0)) && (param_3 != (char *)0x0)) &&
         ((*param_2 != '\0' && (*param_3 != '\0')))) {
        this[0x549] = (DlgLogin)0x1;
        FUN_10001e3dc(local_38,param_2);
        FUN_10001e3dc(local_50,param_3);
        std::string::operator=((string *)(this + 0x4e8),(string *)local_38);
        std::string::operator=((string *)(this + 0x500),(string *)local_50);
        this[0x256] = (DlgLogin)0x0;
        if (local_39 < '\0') {
          operator_delete(local_50[0]);
        }
        if (local_21 < '\0') {
          operator_delete(local_38[0]);
        }
        SaveLocalConfig(this);
        LGM::_SaveLocalConfig();
        StartLoginConnect(this);
        return;
      }
      pcVar1 = (char *)0x1100a;
    }
  }
  else {
    pcVar1 = (char *)0x4012;
  }
  AbortInteractiveLoginWithError((uint)this,pcVar1);
  return;
}



