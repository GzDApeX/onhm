// ==== ONHMPrepareNativeRuntime @ 100bfa734 ====

/* ONHMPrepareNativeRuntime(NSString*) */

void ONHMPrepareNativeRuntime(NSString *param_1)

{
  int iVar1;
  ID IVar2;
  ID IVar3;
  ID IVar4;
  char *pcVar5;
  size_t sVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  ID IVar11;
  long lVar12;
  undefined8 local_140;
  byte local_131;
  undefined8 local_130;
  long lStack_128;
  long *local_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined1 auStack_f0 [128];
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  IVar2 = NSThread::isMainThread((ID)PTR__OBJC_CLASS___NSThread_100f82f58);
  IVar3 = 0;
  if ((param_1 != (NSString *)0x0) && ((int)IVar2 != 0 && _g_pApplication == 0)) {
    uStack_108 = 0;
    local_110 = 0;
    uStack_f8 = 0;
    uStack_100 = 0;
    lStack_128 = 0;
    local_130 = 0;
    uStack_118 = 0;
    local_120 = (long *)0x0;
    IVar2 = NSConstantArray::countByEnumeratingWithState_objects_count_
                      (0x100f7ba70,&local_130,auStack_f0,0x10);
    if (IVar2 != 0) {
      lVar12 = *local_120;
      uVar7 = *(undefined8 *)PTR__NSFileType_100f7bab8;
      uVar8 = *(undefined8 *)PTR__NSFileTypeRegular_100f7bac0;
      uVar9 = *(undefined8 *)PTR__NSFileSize_100f7bab0;
      do {
        IVar11 = 0;
        do {
          if (*local_120 != lVar12) {
            _objc_enumerationMutation(&PTR__OBJC_CLASS___NSConstantArray_100f7ba70);
          }
          uVar10 = *(undefined8 *)(lStack_128 + IVar11 * 8);
          IVar3 = NSFileManager::defaultManager((ID)PTR__OBJC_CLASS___NSFileManager_100f83110);
          IVar4 = objc_stub::stringByAppendingPathComponent_((ID)param_1,uVar10);
          IVar4 = NSFileManager::attributesOfItemAtPath_error_(IVar3,IVar4,0);
          IVar3 = NSFileManager::objectForKeyedSubscript_(IVar4,uVar7);
          IVar3 = NSFileManager::isEqualToString_(IVar3,uVar8);
          if ((int)IVar3 == 0) goto LAB_100bfa908;
          IVar3 = NSFileManager::objectForKeyedSubscript_(IVar4,uVar9);
          IVar4 = NSFileManager::unsignedLongLongValue(IVar3);
          IVar3 = 0;
          if (IVar4 == 0) goto LAB_100bfa908;
          IVar11 = IVar11 + 1;
        } while (IVar2 != IVar11);
        IVar2 = NSConstantArray::countByEnumeratingWithState_objects_count_
                          (0x100f7ba70,&local_130,auStack_f0,0x10);
      } while (IVar2 != 0);
    }
    local_131 = 0;
    IVar3 = NSFileManager::defaultManager((ID)PTR__OBJC_CLASS___NSFileManager_100f83110);
    IVar2 = NSFileManager::fileExistsAtPath_isDirectory_(IVar3,param_1,&local_131);
    IVar3 = 0;
    if (((int)IVar2 != 0) && ((local_131 & 1) != 0)) {
      IVar3 = objc_stub::stringByStandardizingPath((ID)param_1);
      IVar3 = objc_stub::stringByAppendingString_(IVar3,&cf__);
      pcVar5 = (char *)objc_stub::fileSystemRepresentation(IVar3);
      IVar3 = 0;
      if (pcVar5 != (char *)0x0) {
        sVar6 = _strlen(pcVar5);
        if ((sVar6 < 0x400) && (iVar1 = _chdir(pcVar5), iVar1 == 0)) {
          sVar6 = _strlen(pcVar5);
          _memcpy(&_g_AppPath,pcVar5,sVar6 + 1);
          IVar3 = NSFileManager::defaultManager((ID)PTR__OBJC_CLASS___NSFileManager_100f83110);
          IVar3 = NSFileManager::URLsForDirectory_inDomains_(IVar3,9,1);
          IVar2 = NSFileManager::firstObject(IVar3);
          local_140 = 0;
          IVar3 = 0;
          if (IVar2 != 0) {
            IVar3 = NSFileManager::defaultManager((ID)PTR__OBJC_CLASS___NSFileManager_100f83110);
            IVar3 = NSFileManager::
                    createDirectoryAtURL_withIntermediateDirectories_attributes_error_
                              (IVar3,IVar2,1,0,&local_140);
            if ((int)IVar3 != 0) {
              IVar3 = NSFileManager::path(IVar2);
              NSFileManager::fileSystemRepresentation(IVar3);
              std::string::assign((char *)&DAT_101029d88);
              std::string::append((char *)&DAT_101029d88);
              _gameThreadId = _pthread_self();
              ONHMUpdateNativeIdentity();
              _ft_set_memory_callback(0,0,0,0);
              IVar3 = 1;
              _g_enableWaterEffect = 1;
              _g_enableSoftWater = 1;
              _g_enableHighQualityWater = 1;
              _g_onhmModernLandscape = 1;
            }
          }
        }
        else {
          IVar3 = 0;
        }
      }
    }
  }
LAB_100bfa908:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(IVar3);
}
