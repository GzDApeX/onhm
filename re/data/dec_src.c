// ==== FUN_100bfd8b8 @ 100bfd8b8 ====

ulong FUN_100bfd8b8(ID param_1,ID param_2,ulong param_3)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined8 uVar5;
  ulong uVar6;
  ID IVar7;
  char *pcVar8;
  ID IVar9;
  ID IVar10;
  ulong uVar11;
  stat sStack_e0;
  
  uVar5 = _objc_opt_class(PTR__OBJC_CLASS___NSString_100f82f60);
  uVar6 = _objc_opt_isKindOfClass(param_1,uVar5);
  if (((uVar6 & 1) != 0) && (IVar7 = objc_stub::isAbsolutePath(param_1), (int)IVar7 != 0)) {
    iVar2 = FUN_100bfd208(param_2);
    if (param_3 == 0) {
      return 0xffffffff;
    }
    if (iVar2 == 0) {
      return 0xffffffff;
    }
    pcVar8 = (char *)objc_stub::fileSystemRepresentation(param_1);
    uVar3 = _open(pcVar8,0x100100);
    uVar6 = (ulong)uVar3;
    if ((int)uVar3 < 0) {
      return 0xffffffff;
    }
    IVar7 = objc_stub::componentsSeparatedByString_(param_2,&cf__);
    uVar11 = 0;
    do {
      IVar9 = objc_stub::count(IVar7);
      iVar2 = (int)uVar6;
      if (IVar9 <= uVar11) {
        iVar4 = _fstat(iVar2,&sStack_e0);
        if ((iVar4 == 0) &&
           (((short)sStack_e0.st_mode < -0x7000 && 0 < sStack_e0.st_size) &&
            (ulong)sStack_e0.st_size <= param_3)) {
          return uVar6;
        }
        _close(iVar2);
        return 0xffffffff;
      }
      IVar9 = objc_stub::count(IVar7);
      IVar10 = objc_stub::objectAtIndexedSubscript_(IVar7,uVar11);
      IVar10 = objc_stub::fileSystemRepresentation(IVar10);
      uVar1 = 0x100;
      if (uVar11 + 1 != IVar9) {
        uVar1 = 0x100100;
      }
      uVar6 = _openat(uVar6,IVar10,uVar1);
      _close(iVar2);
      uVar11 = uVar11 + 1;
    } while (-1 < (int)uVar6);
  }
  return 0xffffffff;
}



// ==== FUN_100bfda10 @ 100bfda10 ====

void FUN_100bfda10(undefined8 param_1,undefined8 param_2,long param_3)

{
  long lVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  FILE *pFVar5;
  char *pcVar6;
  FILE *pFVar7;
  size_t sVar8;
  size_t sVar9;
  undefined8 uVar10;
  ID self;
  long lVar11;
  ulong uVar12;
  long lVar13;
  undefined1 *puStack_200a0;
  long lStack_20098;
  undefined1 *puStack_20090;
  size_t sStack_20088;
  undefined8 uStack_20080;
  undefined1 auStack_20070 [65536];
  undefined1 auStack_10070 [65552];
  
  iVar3 = (*(code *)PTR____chkstk_darwin_100f7c490)();
  lVar11 = *(long *)PTR____stack_chk_guard_100f7c500;
  pFVar5 = _fdopen(iVar3,"rb");
  if (pFVar5 == (FILE *)0x0) {
    _close(iVar3);
  }
  else {
    pcVar6 = (char *)objc_stub::fileSystemRepresentation(self);
    iVar3 = _open(pcVar6,0xb01);
    if (iVar3 < 0) {
      _fclose(pFVar5);
    }
    else {
      pFVar7 = _fdopen(iVar3,"wb");
      if (pFVar7 == (FILE *)0x0) {
        _close(iVar3);
        _fclose(pFVar5);
      }
      else {
        if (param_3 != 0) {
          uStack_20080 = 0;
          lStack_20098 = 0;
          puStack_200a0 = (undefined1 *)0x0;
          sStack_20088 = 0;
          puStack_20090 = (undefined1 *)0x0;
          iVar3 = _compression_stream_init(&puStack_200a0,1,0x306);
          if (iVar3 == 0) {
            lVar13 = 0;
            bVar2 = false;
            do {
              if ((sStack_20088 == 0) && (bVar2 == false)) {
                sVar8 = _fread(auStack_10070,1,0x10000,pFVar5);
                iVar3 = _ferror(pFVar5);
                if (iVar3 != 0) break;
                puStack_20090 = auStack_10070;
                bVar2 = sVar8 < 0x10000;
                sStack_20088 = sVar8;
              }
              sVar8 = sStack_20088;
              puStack_200a0 = auStack_20070;
              lStack_20098 = 0x10000;
              iVar3 = _compression_stream_process(&puStack_200a0,bVar2);
              lVar1 = lStack_20098;
              uVar12 = 0x10000 - lStack_20098;
              if (((ulong)(param_3 - lVar13) < uVar12) ||
                 (((lStack_20098 != 0x10000 &&
                   (sVar9 = _fwrite(auStack_20070,1,uVar12,pFVar7), sVar9 != uVar12)) ||
                  (iVar3 == -1)))) break;
              lVar13 = uVar12 + lVar13;
              if (iVar3 == 1) {
                if ((sStack_20088 == 0) &&
                   ((bVar2 != false || (iVar3 = _fgetc(pFVar5), iVar3 == -1)))) {
                  iVar3 = _ferror(pFVar5);
                  _compression_stream_destroy(&puStack_200a0);
                  bVar2 = false;
                  if ((iVar3 == 0) && (lVar13 == param_3)) {
                    iVar3 = _ferror(pFVar7);
                    bVar2 = iVar3 == 0;
                  }
                  goto LAB_100bfdbe8;
                }
                break;
              }
            } while (((bVar2 == false) || (lVar1 != 0x10000)) || (sVar8 != sStack_20088));
            _compression_stream_destroy(&puStack_200a0);
          }
        }
        bVar2 = false;
LAB_100bfdbe8:
        iVar3 = _fclose(pFVar5);
        iVar4 = _fclose(pFVar7);
        if ((bVar2) && (iVar4 == 0 && iVar3 == 0)) {
          uVar10 = 1;
          goto LAB_100bfdc20;
        }
      }
      pcVar6 = (char *)objc_stub::fileSystemRepresentation(self);
      _unlink(pcVar6);
    }
  }
  uVar10 = 0;
LAB_100bfdc20:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != lVar11) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(uVar10);
  }
  return;
}



