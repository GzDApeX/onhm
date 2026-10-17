// ==== FUN_100bfd5f4 @ 100bfd5f4 ====

void FUN_100bfd5f4(void)

{
  off_t oVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  ID IVar5;
  ID IVar6;
  ID IVar7;
  FILE *pFVar8;
  size_t sVar9;
  ID self;
  long lVar10;
  ulong uVar11;
  long lVar12;
  undefined1 auVar13 [16];
  CC_SHA256_CTX CStack_10170;
  stat sStack_10108;
  uchar auStack_10078 [32];
  stat asStack_10058 [455];
  
  auVar13 = (*(code *)PTR____chkstk_darwin_100f7c490)();
  self = auVar13._8_8_;
  IVar7 = auVar13._0_8_;
  lVar10 = *(long *)PTR____stack_chk_guard_100f7c500;
  pcVar4 = (char *)objc_stub::fileSystemRepresentation(IVar7);
  iVar2 = _lstat(pcVar4,asStack_10058);
  IVar5 = 0;
  if ((iVar2 != 0) || ((asStack_10058[0].st_mode & 0xf000) != 0x4000)) goto LAB_100bfd760;
  IVar5 = objc_stub::objectForKeyedSubscript_(self,&cf_path);
  IVar5 = objc_stub::componentsSeparatedByString_(IVar5,&cf__);
  IVar6 = objc_stub::count(IVar5);
  if (IVar6 != 0) {
    uVar11 = 0;
    do {
      IVar6 = objc_stub::objectAtIndexedSubscript_(IVar5,uVar11);
      IVar7 = objc_stub::stringByAppendingPathComponent_(IVar7,IVar6);
      pcVar4 = (char *)objc_stub::fileSystemRepresentation(IVar7);
      iVar2 = _lstat(pcVar4,asStack_10058);
      if (iVar2 != 0) goto LAB_100bfd75c;
      uVar11 = uVar11 + 1;
      IVar6 = objc_stub::count(IVar5);
      oVar1 = asStack_10058[0].st_size;
      if (uVar11 < IVar6) {
        if ((asStack_10058[0].st_mode & 0xf000) != 0x4000) goto LAB_100bfd75c;
      }
      else {
        if ((-0x7001 < (short)asStack_10058[0].st_mode) || (asStack_10058[0].st_size < 0))
        goto LAB_100bfd75c;
        IVar6 = objc_stub::objectForKeyedSubscript_(self,&cf_bytes);
        IVar6 = objc_stub::unsignedLongLongValue(IVar6);
        if (oVar1 != IVar6) goto LAB_100bfd75c;
      }
      IVar6 = objc_stub::count(IVar5);
    } while (uVar11 < IVar6);
  }
  pcVar4 = (char *)objc_stub::fileSystemRepresentation(IVar7);
  iVar2 = _open(pcVar4,0x100);
  if (-1 < iVar2) {
    iVar3 = _fstat(iVar2,&sStack_10108);
    if (((iVar3 == 0) && ((short)sStack_10108.st_mode < -0x7000)) && (-1 < sStack_10108.st_size)) {
      IVar7 = objc_stub::objectForKeyedSubscript_(self,&cf_bytes);
      IVar7 = objc_stub::unsignedLongLongValue(IVar7);
      if ((sStack_10108.st_size == IVar7) && (pFVar8 = _fdopen(iVar2,"rb"), pFVar8 != (FILE *)0x0))
      {
        _CC_SHA256_Init(&CStack_10170);
        sVar9 = _fread(asStack_10058,1,0x10000,pFVar8);
        while (sVar9 != 0) {
          _CC_SHA256_Update(&CStack_10170,asStack_10058,(CC_LONG)sVar9);
          sVar9 = _fread(asStack_10058,1,0x10000,pFVar8);
        }
        iVar2 = _ferror(pFVar8);
        _fclose(pFVar8);
        if (iVar2 == 0) {
          _CC_SHA256_Final(auStack_10078,&CStack_10170);
          IVar7 = NSMutableString::stringWithCapacity_
                            ((ID)PTR__OBJC_CLASS___NSMutableString_100f82fa0,0x40);
          lVar12 = 0;
          do {
            NSMutableString::appendFormat_(IVar7,&cf__02x);
            lVar12 = lVar12 + 1;
          } while (lVar12 != 0x20);
          IVar5 = objc_stub::objectForKeyedSubscript_(self,&cf_sha256);
          IVar5 = NSMutableString::isEqualToString_(IVar7,IVar5);
          goto LAB_100bfd760;
        }
        goto LAB_100bfd75c;
      }
    }
    _close(iVar2);
  }
LAB_100bfd75c:
  IVar5 = 0;
LAB_100bfd760:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == lVar10) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(IVar5);
}



