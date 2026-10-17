// ==== FUN_100bfbebc @ 100bfbebc ====

void FUN_100bfbebc(long param_1)

{
  cfstringStruct *pcVar1;
  ID IVar2;
  
  *(undefined1 *)(*(long *)(param_1 + 0x20) + (long)ONHMNativeGameView::_assetPreparing) = 0;
  if (*(ID *)(param_1 + 0x28) != 0) {
    IVar2 = objc_stub::copy(*(ID *)(param_1 + 0x28));
    *(ID *)(*(long *)(param_1 + 0x20) + (long)ONHMNativeGameView::_assetDirectory) = IVar2;
    objc_stub::setText_(*(ID *)(*(long *)(param_1 + 0x20) + (long)ONHMNativeGameView::_status),
                        &cf_Dn_h_bck_W_TR8nb_);
    objc_stub::setNeedsLayout(*(ID *)(param_1 + 0x20));
    return;
  }
  *(undefined1 *)(*(long *)(param_1 + 0x20) + (long)ONHMNativeGameView::_graphicsFailed) = 1;
  IVar2 = objc_stub::isEqualToString_(*(ID *)(param_1 + 0x30),&cf_base_resources_required);
  pcVar1 = &cfstringStruct_100f7b5c0;
  if ((int)IVar2 == 0) {
    pcVar1 = &cf_DnQY1Y_hgS_uX_Pzzbe__teW_xS0;
  }
  objc_stub::setText_(*(ID *)(*(long *)(param_1 + 0x20) + (long)ONHMNativeGameView::_status),pcVar1)
  ;
  return;
}



// ==== FUN_100bfd448 @ 100bfd448 ====

void FUN_100bfd448(ID param_1,ID param_2)

{
  int iVar1;
  ID self;
  char *pcVar2;
  ID IVar3;
  ID self_00;
  ID IVar4;
  long lVar5;
  ID IVar6;
  undefined8 local_1b0;
  long lStack_1a8;
  long *local_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  undefined8 uStack_188;
  undefined8 uStack_180;
  undefined8 uStack_178;
  stat sStack_168;
  undefined1 auStack_d8 [128];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  self = NSFileManager::defaultManager((ID)PTR__OBJC_CLASS___NSFileManager_100f83110);
  pcVar2 = (char *)objc_stub::fileSystemRepresentation(param_1);
  iVar1 = _lstat(pcVar2,&sStack_168);
  IVar3 = 0;
  if ((iVar1 == 0) && ((sStack_168.st_mode & 0xf000) == 0x4000)) {
    uStack_188 = 0;
    local_190 = 0;
    uStack_178 = 0;
    uStack_180 = 0;
    lStack_1a8 = 0;
    local_1b0 = 0;
    uStack_198 = 0;
    local_1a0 = (long *)0x0;
    self_00 = objc_stub::componentsSeparatedByString_(param_2,&cf__);
    IVar4 = objc_stub::countByEnumeratingWithState_objects_count_
                      (self_00,&local_1b0,auStack_d8,0x10);
    if (IVar4 == 0) {
      IVar3 = 1;
    }
    else {
      lVar5 = *local_1a0;
      do {
        IVar6 = 0;
        do {
          if (*local_1a0 != lVar5) {
            _objc_enumerationMutation(self_00);
          }
          param_1 = objc_stub::stringByAppendingPathComponent_
                              (param_1,*(undefined8 *)(lStack_1a8 + IVar6 * 8));
          IVar3 = NSFileManager::fileExistsAtPath_(self,param_1);
          if ((int)IVar3 == 0) {
            IVar3 = NSFileManager::
                    createDirectoryAtPath_withIntermediateDirectories_attributes_error_
                              (self,param_1,0,0,0);
            if ((int)IVar3 == 0) goto LAB_100bfd5bc;
          }
          else {
            pcVar2 = (char *)objc_stub::fileSystemRepresentation(param_1);
            iVar1 = _lstat(pcVar2,&sStack_168);
            IVar3 = 0;
            if ((iVar1 != 0) || ((sStack_168.st_mode & 0xf000) != 0x4000)) goto LAB_100bfd5bc;
          }
          IVar6 = IVar6 + 1;
        } while (IVar4 != IVar6);
        IVar4 = objc_stub::countByEnumeratingWithState_objects_count_
                          (self_00,&local_1b0,auStack_d8,0x10);
        IVar3 = 1;
      } while (IVar4 != 0);
    }
  }
LAB_100bfd5bc:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(IVar3);
  }
  return;
}



// ==== FUN_100bfd40c @ 100bfd40c ====

bool FUN_100bfd40c(ID param_1)

{
  int iVar1;
  char *pcVar2;
  stat sStack_a0;
  
  pcVar2 = (char *)objc_stub::fileSystemRepresentation(param_1);
  iVar1 = _lstat(pcVar2,&sStack_a0);
  return iVar1 == 0 && (sStack_a0.st_mode & 0xf000) == 0x4000;
}



