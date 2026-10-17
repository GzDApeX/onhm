// ==== ParseAuthResponse @ 100bf79c8 ====

/* WARNING: Function: _objc_retainAutoreleasedReturnValue replaced with injection:
   _objc_retain_fixup */
/* WARNING: Function: _objc_release replaced with injection: _objc_release_fixup */
/* WARNING: Removing unreachable block (ram,0x000100bf7ba8) */
/* WARNING: Removing unreachable block (ram,0x000100bf7bb4) */
/* WARNING: Removing unreachable block (ram,0x000100bf7b9c) */
/* WARNING: Removing unreachable block (ram,0x000100bf7be0) */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* onhm_ios_auth::ParseAuthResponse(std::string const&, onhm_ios_auth::Result&) */

undefined8 onhm_ios_auth::ParseAuthResponse(string *param_1,Result *param_2)

{
  int iVar1;
  ID IVar2;
  ulong uVar3;
  long lVar4;
  long lVar5;
  ID IVar6;
  char *pcVar7;
  long *******ppppppplVar8;
  undefined8 uVar9;
  void *local_b8;
  undefined8 uStack_b0;
  long local_a8;
  void *local_a0;
  long lStack_98;
  undefined8 local_90;
  void *local_88;
  long lStack_80;
  undefined8 local_78;
  long *******local_70;
  long local_68;
  undefined8 local_60;
  undefined8 local_58;
  long local_50;
  undefined8 local_48;
  
  param_2[0x11] = (Result)0x0;
  if ((char)param_2[0x3f] < '\0') {
    **(undefined1 **)(param_2 + 0x28) = 0;
    *(undefined8 *)(param_2 + 0x30) = 0;
    if ((char)param_2[0x57] < '\0') goto LAB_100bf7a20;
LAB_100bf7a00:
    param_2[0x40] = (Result)0x0;
    param_2[0x57] = (Result)0x0;
  }
  else {
    param_2[0x28] = (Result)0x0;
    param_2[0x3f] = (Result)0x0;
    if (-1 < (char)param_2[0x57]) goto LAB_100bf7a00;
LAB_100bf7a20:
    **(undefined1 **)(param_2 + 0x40) = 0;
    *(undefined8 *)(param_2 + 0x48) = 0;
  }
  *(undefined8 *)(param_2 + 0x18) = 0;
  *(undefined2 *)(param_2 + 0x58) = 0;
  if ((char)param_2[0x77] < '\0') {
    **(undefined1 **)(param_2 + 0x60) = 0;
    *(undefined8 *)(param_2 + 0x68) = 0;
    if ((char)param_2[0x8f] < '\0') goto LAB_100bf7ab0;
LAB_100bf7a50:
    param_2[0x78] = (Result)0x0;
    param_2[0x8f] = (Result)0x0;
    if (-1 < (char)param_2[0xa7]) goto LAB_100bf7a60;
LAB_100bf7ac4:
    **(undefined1 **)(param_2 + 0x90) = 0;
    *(undefined8 *)(param_2 + 0x98) = 0;
    if ((char)param_2[0xbf] < '\0') goto LAB_100bf7ad8;
LAB_100bf7a70:
    param_2[0xa8] = (Result)0x0;
    param_2[0xbf] = (Result)0x0;
    if (-1 < (char)param_2[0xd7]) goto LAB_100bf7a80;
LAB_100bf7aec:
    **(undefined1 **)(param_2 + 0xc0) = 0;
    *(undefined8 *)(param_2 + 200) = 0;
    if ((char)param_2[0xef] < '\0') goto LAB_100bf7b00;
LAB_100bf7a90:
    param_2[0xd8] = (Result)0x0;
    param_2[0xef] = (Result)0x0;
  }
  else {
    param_2[0x60] = (Result)0x0;
    param_2[0x77] = (Result)0x0;
    if (-1 < (char)param_2[0x8f]) goto LAB_100bf7a50;
LAB_100bf7ab0:
    **(undefined1 **)(param_2 + 0x78) = 0;
    *(undefined8 *)(param_2 + 0x80) = 0;
    if ((char)param_2[0xa7] < '\0') goto LAB_100bf7ac4;
LAB_100bf7a60:
    param_2[0x90] = (Result)0x0;
    param_2[0xa7] = (Result)0x0;
    if (-1 < (char)param_2[0xbf]) goto LAB_100bf7a70;
LAB_100bf7ad8:
    **(undefined1 **)(param_2 + 0xa8) = 0;
    *(undefined8 *)(param_2 + 0xb0) = 0;
    if ((char)param_2[0xd7] < '\0') goto LAB_100bf7aec;
LAB_100bf7a80:
    param_2[0xc0] = (Result)0x0;
    param_2[0xd7] = (Result)0x0;
    if (-1 < (char)param_2[0xef]) goto LAB_100bf7a90;
LAB_100bf7b00:
    **(undefined1 **)(param_2 + 0xd8) = 0;
    *(undefined8 *)(param_2 + 0xe0) = 0;
  }
  IVar2 = FUN_100bf7360();
  local_58 = (char *)0x0;
  local_50 = 0;
  local_48 = 0;
  local_70 = (long *******)0x0;
  local_68 = 0;
  local_60 = 0;
  if ((IVar2 == 0) || (uVar3 = FUN_100bf7484(IVar2,&cf_status,&local_58), (uVar3 & 1) == 0)) {
    uVar9 = 0;
    goto joined_r0x000100bf7b88;
  }
  FUN_100bf7484(IVar2,&cf_reason,&local_70);
  pcVar7 = (char *)&local_58;
  if (local_48._7_1_ == '\x01') {
LAB_100bf7bf8:
    if (*pcVar7 != '0') goto LAB_100bf7c04;
    goto LAB_100bf7c74;
  }
  if (local_48._7_1_ == '\x03') {
    if ((short)local_58 != 0x3035 || local_58._2_1_ != '2') {
LAB_100bf7bd4:
      if ((local_48 < 0) && (pcVar7 = local_58, local_50 == 1)) goto LAB_100bf7bf8;
      goto LAB_100bf7c04;
    }
    if (local_60 < 0) {
      ppppppplVar8 = local_70;
      if (local_68 == 0xe) goto LAB_100bf7d0c;
      goto LAB_100bf7bd4;
    }
    if (local_60._7_1_ != '\x0e') goto LAB_100bf7bd4;
    ppppppplVar8 = (long *******)&local_70;
LAB_100bf7d0c:
    if (*ppppppplVar8 != (long ******)0x5f544e554f434341 ||
        *(long *)((long)ppppppplVar8 + 6) != 0x44454e4e41425f54) goto LAB_100bf7bd4;
    param_2[0x58] = (Result)0x1;
    FUN_100bf7484(IVar2,&cf_msg,param_2 + 0x60);
    FUN_100bf7484(IVar2,&cf_start,param_2 + 0x78);
    FUN_100bf7484(IVar2,&cf_end,param_2 + 0x90);
    IVar2 = objc_stub::objectForKey_(IVar2,&cf_ban);
    uVar9 = _objc_opt_class(PTR__OBJC_CLASS___NSDictionary_100f82fe8);
    uVar3 = _objc_opt_isKindOfClass(IVar2,uVar9);
    if ((uVar3 & 1) != 0) {
      FUN_100bf7484(IVar2,&cf_reason_code,param_2 + 0xa8);
      FUN_100bf7484(IVar2,&cf_started_at,param_2 + 0xc0);
      FUN_100bf7484(IVar2,&cf_expires_at,param_2 + 0xd8);
      IVar2 = objc_stub::objectForKey_(IVar2,&cf_permanent);
      if (IVar2 != 0) {
        lVar4 = _CFGetTypeID(IVar2);
        lVar5 = _CFBooleanGetTypeID();
        if (lVar4 == lVar5) {
          IVar2 = objc_stub::boolValue(IVar2);
          param_2[0x59] = SUB81(IVar2,0);
        }
      }
    }
LAB_100bf7e4c:
    uVar9 = 1;
    goto joined_r0x000100bf7b88;
  }
LAB_100bf7c04:
  if (local_60 < 0) {
    ppppppplVar8 = local_70;
    if (local_68 == 0x13) goto LAB_100bf7c2c;
  }
  else if (local_60._7_1_ == '\x13') {
    ppppppplVar8 = (long *******)&local_70;
LAB_100bf7c2c:
    if ((*ppppppplVar8 == (long ******)0x5f44494c41564e49 &&
        ppppppplVar8[1] == (long ******)0x49544e4544455243) &&
        *(long *)((long)ppppppplVar8 + 0xb) == 0x534c4149544e4544) goto LAB_100bf7e4c;
  }
LAB_100bf7c74:
  local_88 = (void *)0x0;
  lStack_80 = 0;
  local_78 = 0;
  local_a0 = (void *)0x0;
  lStack_98 = 0;
  local_90 = 0;
  local_b8 = (void *)0x0;
  uStack_b0 = 0;
  local_a8 = 0;
  if (local_48 < 0) {
    pcVar7 = local_58;
    if (local_50 == 1) goto LAB_100bf7cb0;
LAB_100bf7f60:
    uVar9 = 0;
  }
  else {
    if (local_48._7_1_ != '\x01') goto LAB_100bf7f60;
    pcVar7 = (char *)&local_58;
LAB_100bf7cb0:
    if ((*pcVar7 != '0') || (iVar1 = FUN_100bf7484(IVar2,&cf_gluid,&local_88), iVar1 == 0))
    goto LAB_100bf7f60;
    if ((long)local_78 < 0) {
      if (0xfffffffffffffbff < lStack_80 - 0x401U) goto LAB_100bf7e6c;
      goto LAB_100bf7f60;
    }
    if (local_78._7_1_ == '\0') goto LAB_100bf7f60;
LAB_100bf7e6c:
    iVar1 = FUN_100bf7484(IVar2,&cf_game_login_token,&local_a0);
    if (iVar1 == 0) goto LAB_100bf7f60;
    if ((long)local_90 < 0) {
      if (0xfffffffffffeffff < lStack_98 - 0x10001U) goto LAB_100bf7ea8;
      goto LAB_100bf7f60;
    }
    if (local_90._7_1_ == '\0') goto LAB_100bf7f60;
LAB_100bf7ea8:
    IVar6 = objc_stub::objectForKey_(IVar2,&cf_expires_in);
    if ((IVar6 != 0) &&
       ((iVar1 = FUN_100bf7484(IVar2,&cf_expires_in,&local_b8), iVar1 == 0 ||
        (iVar1 = FUN_100bf8068(&local_b8,param_2 + 0x18), iVar1 == 0)))) goto LAB_100bf7f60;
    if ((char)param_2[0x3f] < '\0') {
      operator_delete(*(void **)(param_2 + 0x28));
      *(undefined8 *)(param_2 + 0x28) = 0;
      *(undefined8 *)(param_2 + 0x30) = 0;
      *(undefined8 *)(param_2 + 0x38) = 0;
    }
    *(long *)(param_2 + 0x30) = lStack_80;
    *(void **)(param_2 + 0x28) = local_88;
    *(ulong *)(param_2 + 0x38) = local_78;
    local_78 = local_78 & 0xffffffffffffff;
    local_88 = (void *)((ulong)local_88 & 0xffffffffffffff00);
    if ((char)param_2[0x57] < '\0') {
      operator_delete(*(void **)(param_2 + 0x40));
      *(undefined8 *)(param_2 + 0x40) = 0;
      *(undefined8 *)(param_2 + 0x48) = 0;
      *(undefined8 *)(param_2 + 0x50) = 0;
    }
    *(long *)(param_2 + 0x48) = lStack_98;
    *(void **)(param_2 + 0x40) = local_a0;
    *(ulong *)(param_2 + 0x50) = local_90;
    local_90 = local_90 & 0xffffffffffffff;
    local_a0 = (void *)((ulong)local_a0 & 0xffffffffffffff00);
    uVar9 = 1;
    param_2[0x11] = (Result)0x1;
  }
  if (local_a8 < 0) {
    operator_delete(local_b8);
  }
  if ((long)local_90 < 0) {
    operator_delete(local_a0);
  }
  if ((long)local_78 < 0) {
    operator_delete(local_88);
  }
joined_r0x000100bf7b88:
  if (local_60 < 0) {
    operator_delete(local_70);
  }
  return uVar9;
}



