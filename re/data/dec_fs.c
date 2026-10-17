// ==== existFile @ 100161f58 ====

/* glitch::io::CMTFileSystem::existFile(char const*) const */

bool glitch::io::CMTFileSystem::existFile(char *param_1)

{
  bool bVar1;
  int iVar2;
  void *pvVar3;
  CFileSystem *in_x1;
  char *in_x2;
  long lVar4;
  ulong uVar5;
  ulong uVar6;
  CFile *local_38;
  
  lVar4 = *(long *)(param_1 + 0x60);
  if (*(long *)(param_1 + 0x68) != lVar4) {
    uVar5 = 0;
    uVar6 = 1;
    do {
      iVar2 = CPackReader::findFile(*(CPackReader **)(lVar4 + uVar5 * 8),(char *)in_x1);
      if (iVar2 != -1) {
        return true;
      }
      lVar4 = *(long *)(param_1 + 0x60);
      bVar1 = uVar6 < (ulong)(*(long *)(param_1 + 0x68) - lVar4 >> 3);
      uVar5 = uVar6;
      uVar6 = (ulong)((int)uVar6 + 1);
    } while (bVar1);
  }
  lVar4 = *(long *)(param_1 + 0x10);
  if (*(long *)(param_1 + 0x18) != lVar4) {
    uVar5 = 0;
    uVar6 = 1;
    do {
      iVar2 = CZipReader::findFile(*(CZipReader **)(lVar4 + uVar5 * 8),(char *)in_x1);
      if (iVar2 != -1) {
        return true;
      }
      lVar4 = *(long *)(param_1 + 0x10);
      bVar1 = uVar6 < (ulong)(*(long *)(param_1 + 0x18) - lVar4 >> 3);
      uVar5 = uVar6;
      uVar6 = (ulong)((int)uVar6 + 1);
    } while (bVar1);
  }
  lVar4 = *(long *)(param_1 + 0x28);
  if (*(long *)(param_1 + 0x30) != lVar4) {
    uVar5 = 0;
    uVar6 = 1;
    do {
      iVar2 = CPakReader::findFile(*(char **)(lVar4 + uVar5 * 8));
      if (iVar2 != -1) {
        return true;
      }
      lVar4 = *(long *)(param_1 + 0x28);
      bVar1 = uVar6 < (ulong)(*(long *)(param_1 + 0x30) - lVar4 >> 3);
      uVar5 = uVar6;
      uVar6 = (ulong)((int)uVar6 + 1);
    } while (bVar1);
  }
  lVar4 = *(long *)(param_1 + 0x40);
  if (*(long *)(param_1 + 0x48) != lVar4) {
    uVar5 = 0;
    uVar6 = 1;
    do {
      iVar2 = CUnZipReader::findFile(*(char **)(lVar4 + uVar5 * 8));
      if (iVar2 != -1) {
        return true;
      }
      lVar4 = *(long *)(param_1 + 0x40);
      bVar1 = uVar6 < (ulong)(*(long *)(param_1 + 0x48) - lVar4 >> 3);
      uVar5 = uVar6;
      uVar6 = (ulong)((int)uVar6 + 1);
    } while (bVar1);
  }
  if ((param_1[0x58] & 1U) == 0) {
    CFileSystem::open(in_x1,"rb",in_x2);
    bVar1 = local_38 != (CFile *)0x0;
    if ((local_38 != (CFile *)0x0) &&
       (iVar2 = *(int *)local_38, *(int *)local_38 = iVar2 + -1, iVar2 + -1 == 0)) {
      pvVar3 = (void *)CFile::~CFile(local_38);
      operator_delete(pvVar3);
    }
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}



// ==== AddResPatchToFileSystem @ 1000e9678 ====

/* AddResPatchToFileSystem(glitch::io::CMTFileSystem*) */

void AddResPatchToFileSystem(CMTFileSystem *param_1)

{
  int iVar1;
  CPackReader *this;
  long *plVar2;
  undefined8 *puVar3;
  CPackReader *local_1a0;
  undefined8 *local_198;
  undefined8 *local_190;
  undefined8 *local_188;
  undefined8 **local_180;
  CPackReader **ppCStack_178;
  undefined8 **local_170;
  undefined8 *local_168;
  char local_160 [264];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_198 = (undefined8 *)0x0;
  local_190 = (undefined8 *)0x0;
  local_188 = (undefined8 *)0x0;
  local_160[0x100] = '\0';
  local_160[0x101] = '\0';
  local_160[0x102] = '\0';
  local_160[0x103] = '\0';
  local_160[0xe8] = '\0';
  local_160[0xe9] = '\0';
  local_160[0xea] = '\0';
  local_160[0xeb] = '\0';
  local_160[0xec] = '\0';
  local_160[0xed] = '\0';
  local_160[0xee] = '\0';
  local_160[0xef] = '\0';
  local_160[0xe0] = '\0';
  local_160[0xe1] = '\0';
  local_160[0xe2] = '\0';
  local_160[0xe3] = '\0';
  local_160[0xe4] = '\0';
  local_160[0xe5] = '\0';
  local_160[0xe6] = '\0';
  local_160[0xe7] = '\0';
  local_160[0xf8] = '\0';
  local_160[0xf9] = '\0';
  local_160[0xfa] = '\0';
  local_160[0xfb] = '\0';
  local_160[0xfc] = '\0';
  local_160[0xfd] = '\0';
  local_160[0xfe] = '\0';
  local_160[0xff] = '\0';
  local_160[0xf0] = '\0';
  local_160[0xf1] = '\0';
  local_160[0xf2] = '\0';
  local_160[0xf3] = '\0';
  local_160[0xf4] = '\0';
  local_160[0xf5] = '\0';
  local_160[0xf6] = '\0';
  local_160[0xf7] = '\0';
  local_160[200] = '\0';
  local_160[0xc9] = '\0';
  local_160[0xca] = '\0';
  local_160[0xcb] = '\0';
  local_160[0xcc] = '\0';
  local_160[0xcd] = '\0';
  local_160[0xce] = '\0';
  local_160[0xcf] = '\0';
  local_160[0xc0] = '\0';
  local_160[0xc1] = '\0';
  local_160[0xc2] = '\0';
  local_160[0xc3] = '\0';
  local_160[0xc4] = '\0';
  local_160[0xc5] = '\0';
  local_160[0xc6] = '\0';
  local_160[199] = '\0';
  local_160[0xd8] = '\0';
  local_160[0xd9] = '\0';
  local_160[0xda] = '\0';
  local_160[0xdb] = '\0';
  local_160[0xdc] = '\0';
  local_160[0xdd] = '\0';
  local_160[0xde] = '\0';
  local_160[0xdf] = '\0';
  local_160[0xd0] = '\0';
  local_160[0xd1] = '\0';
  local_160[0xd2] = '\0';
  local_160[0xd3] = '\0';
  local_160[0xd4] = '\0';
  local_160[0xd5] = '\0';
  local_160[0xd6] = '\0';
  local_160[0xd7] = '\0';
  local_160[0xa8] = '\0';
  local_160[0xa9] = '\0';
  local_160[0xaa] = '\0';
  local_160[0xab] = '\0';
  local_160[0xac] = '\0';
  local_160[0xad] = '\0';
  local_160[0xae] = '\0';
  local_160[0xaf] = '\0';
  local_160[0xa0] = '\0';
  local_160[0xa1] = '\0';
  local_160[0xa2] = '\0';
  local_160[0xa3] = '\0';
  local_160[0xa4] = '\0';
  local_160[0xa5] = '\0';
  local_160[0xa6] = '\0';
  local_160[0xa7] = '\0';
  local_160[0xb8] = '\0';
  local_160[0xb9] = '\0';
  local_160[0xba] = '\0';
  local_160[0xbb] = '\0';
  local_160[0xbc] = '\0';
  local_160[0xbd] = '\0';
  local_160[0xbe] = '\0';
  local_160[0xbf] = '\0';
  local_160[0xb0] = '\0';
  local_160[0xb1] = '\0';
  local_160[0xb2] = '\0';
  local_160[0xb3] = '\0';
  local_160[0xb4] = '\0';
  local_160[0xb5] = '\0';
  local_160[0xb6] = '\0';
  local_160[0xb7] = '\0';
  local_160[0x88] = '\0';
  local_160[0x89] = '\0';
  local_160[0x8a] = '\0';
  local_160[0x8b] = '\0';
  local_160[0x8c] = '\0';
  local_160[0x8d] = '\0';
  local_160[0x8e] = '\0';
  local_160[0x8f] = '\0';
  local_160[0x80] = '\0';
  local_160[0x81] = '\0';
  local_160[0x82] = '\0';
  local_160[0x83] = '\0';
  local_160[0x84] = '\0';
  local_160[0x85] = '\0';
  local_160[0x86] = '\0';
  local_160[0x87] = '\0';
  local_160[0x98] = '\0';
  local_160[0x99] = '\0';
  local_160[0x9a] = '\0';
  local_160[0x9b] = '\0';
  local_160[0x9c] = '\0';
  local_160[0x9d] = '\0';
  local_160[0x9e] = '\0';
  local_160[0x9f] = '\0';
  local_160[0x90] = '\0';
  local_160[0x91] = '\0';
  local_160[0x92] = '\0';
  local_160[0x93] = '\0';
  local_160[0x94] = '\0';
  local_160[0x95] = '\0';
  local_160[0x96] = '\0';
  local_160[0x97] = '\0';
  local_160[0x68] = '\0';
  local_160[0x69] = '\0';
  local_160[0x6a] = '\0';
  local_160[0x6b] = '\0';
  local_160[0x6c] = '\0';
  local_160[0x6d] = '\0';
  local_160[0x6e] = '\0';
  local_160[0x6f] = '\0';
  local_160[0x60] = '\0';
  local_160[0x61] = '\0';
  local_160[0x62] = '\0';
  local_160[99] = '\0';
  local_160[100] = '\0';
  local_160[0x65] = '\0';
  local_160[0x66] = '\0';
  local_160[0x67] = '\0';
  local_160[0x78] = '\0';
  local_160[0x79] = '\0';
  local_160[0x7a] = '\0';
  local_160[0x7b] = '\0';
  local_160[0x7c] = '\0';
  local_160[0x7d] = '\0';
  local_160[0x7e] = '\0';
  local_160[0x7f] = '\0';
  local_160[0x70] = '\0';
  local_160[0x71] = '\0';
  local_160[0x72] = '\0';
  local_160[0x73] = '\0';
  local_160[0x74] = '\0';
  local_160[0x75] = '\0';
  local_160[0x76] = '\0';
  local_160[0x77] = '\0';
  local_160[0x48] = '\0';
  local_160[0x49] = '\0';
  local_160[0x4a] = '\0';
  local_160[0x4b] = '\0';
  local_160[0x4c] = '\0';
  local_160[0x4d] = '\0';
  local_160[0x4e] = '\0';
  local_160[0x4f] = '\0';
  local_160[0x40] = '\0';
  local_160[0x41] = '\0';
  local_160[0x42] = '\0';
  local_160[0x43] = '\0';
  local_160[0x44] = '\0';
  local_160[0x45] = '\0';
  local_160[0x46] = '\0';
  local_160[0x47] = '\0';
  local_160[0x58] = '\0';
  local_160[0x59] = '\0';
  local_160[0x5a] = '\0';
  local_160[0x5b] = '\0';
  local_160[0x5c] = '\0';
  local_160[0x5d] = '\0';
  local_160[0x5e] = '\0';
  local_160[0x5f] = '\0';
  local_160[0x50] = '\0';
  local_160[0x51] = '\0';
  local_160[0x52] = '\0';
  local_160[0x53] = '\0';
  local_160[0x54] = '\0';
  local_160[0x55] = '\0';
  local_160[0x56] = '\0';
  local_160[0x57] = '\0';
  local_160[0x28] = '\0';
  local_160[0x29] = '\0';
  local_160[0x2a] = '\0';
  local_160[0x2b] = '\0';
  local_160[0x2c] = '\0';
  local_160[0x2d] = '\0';
  local_160[0x2e] = '\0';
  local_160[0x2f] = '\0';
  local_160[0x20] = '\0';
  local_160[0x21] = '\0';
  local_160[0x22] = '\0';
  local_160[0x23] = '\0';
  local_160[0x24] = '\0';
  local_160[0x25] = '\0';
  local_160[0x26] = '\0';
  local_160[0x27] = '\0';
  local_160[0x38] = '\0';
  local_160[0x39] = '\0';
  local_160[0x3a] = '\0';
  local_160[0x3b] = '\0';
  local_160[0x3c] = '\0';
  local_160[0x3d] = '\0';
  local_160[0x3e] = '\0';
  local_160[0x3f] = '\0';
  local_160[0x30] = '\0';
  local_160[0x31] = '\0';
  local_160[0x32] = '\0';
  local_160[0x33] = '\0';
  local_160[0x34] = '\0';
  local_160[0x35] = '\0';
  local_160[0x36] = '\0';
  local_160[0x37] = '\0';
  local_160[8] = '\0';
  local_160[9] = '\0';
  local_160[10] = '\0';
  local_160[0xb] = '\0';
  local_160[0xc] = '\0';
  local_160[0xd] = '\0';
  local_160[0xe] = '\0';
  local_160[0xf] = '\0';
  local_160[0] = '\0';
  local_160[1] = '\0';
  local_160[2] = '\0';
  local_160[3] = '\0';
  local_160[4] = '\0';
  local_160[5] = '\0';
  local_160[6] = '\0';
  local_160[7] = '\0';
  local_160[0x18] = '\0';
  local_160[0x19] = '\0';
  local_160[0x1a] = '\0';
  local_160[0x1b] = '\0';
  local_160[0x1c] = '\0';
  local_160[0x1d] = '\0';
  local_160[0x1e] = '\0';
  local_160[0x1f] = '\0';
  local_160[0x10] = '\0';
  local_160[0x11] = '\0';
  local_160[0x12] = '\0';
  local_160[0x13] = '\0';
  local_160[0x14] = '\0';
  local_160[0x15] = '\0';
  local_160[0x16] = '\0';
  local_160[0x17] = '\0';
  while( true ) {
    _sprintf(local_160,"res/res_patch_version%d.bin");
    iVar1 = (**(code **)(*(long *)param_1 + 0x88))(param_1,local_160);
    puVar3 = local_190;
    if (iVar1 == 0) break;
    local_1a0 = (CPackReader *)0x0;
    this = operator_new(0x80);
    glitch::io::CPackReader::CPackReader(this,local_160,true,false);
    local_168 = local_190;
    local_1a0 = this;
    local_180 = &local_168;
    ppCStack_178 = &local_1a0;
    local_170 = &local_198;
    if (local_190 < local_188) {
      *local_190 = this;
      local_190 = local_190 + 1;
    }
    else {
      FUN_100015a00(&local_180);
      local_190 = local_168;
    }
  }
  while (puVar3 != local_198) {
    puVar3 = puVar3 + -1;
    (**(code **)(*(long *)param_1 + 0xf0))(param_1,*puVar3,0,1);
    plVar2 = (long *)*puVar3;
    iVar1 = (int)plVar2[1] + -1;
    *(int *)(plVar2 + 1) = iVar1;
    if (iVar1 == 0) {
      (**(code **)(*plVar2 + 0x10))(plVar2);
      (**(code **)(*plVar2 + 8))(plVar2);
    }
  }
  if (local_198 != (undefined8 *)0x0) {
    local_190 = local_198;
    operator_delete(local_198);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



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



// ==== addFolderFileArchive @ 1004beba4 ====

/* glitch::io::CFileSystem::addFolderFileArchive(char const*, bool, bool) */

bool __thiscall
glitch::io::CFileSystem::addFolderFileArchive
          (CFileSystem *this,char *param_1,bool param_2,bool param_3)

{
  long lVar1;
  undefined8 *puVar2;
  int iVar3;
  CUnZipReader *this_00;
  char *pcVar4;
  ulong uVar5;
  long lVar6;
  CUnZipReader *local_78;
  undefined8 **ppuStack_70;
  CUnZipReader **local_68;
  CFileSystem *local_60;
  undefined8 *local_58;
  
  lVar1 = *(long *)(this + 0x40);
  uVar5 = (ulong)(*(long *)(this + 0x48) - lVar1) >> 3 & 0xffffffff;
  do {
    uVar5 = uVar5 - 1;
    if ((int)uVar5 < 0) {
      this_00 = operator_new(0xb8);
      CUnZipReader::CUnZipReader(this_00,(IFileSystem *)this,param_1,param_2,param_3);
      puVar2 = *(undefined8 **)(this + 0x48);
      ppuStack_70 = &local_58;
      local_68 = &local_78;
      local_78 = this_00;
      if (puVar2 < *(undefined8 **)(this + 0x50)) {
        local_58 = puVar2 + 1;
        *puVar2 = this_00;
      }
      else {
        local_60 = this + 0x40;
        local_58 = puVar2;
        FUN_1004c0c40(&ppuStack_70);
      }
      *(undefined8 **)(this + 0x48) = local_58;
      return local_78 != (CUnZipReader *)0x0;
    }
    lVar6 = *(long *)(lVar1 + (uVar5 & 0x7fffffff) * 8);
    pcVar4 = (char *)(lVar6 + 0xa0);
    if (*(char *)(lVar6 + 0xb7) < '\0') {
      pcVar4 = *(char **)pcVar4;
    }
    iVar3 = _strcmp(param_1,pcVar4);
  } while (iVar3 != 0);
  return false;
}



