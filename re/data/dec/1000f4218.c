// ==== Init @ 1000f4218 ====

/* QuestLog::Init(INetPacket&, Hero*, unsigned int, unsigned int) */

void __thiscall
QuestLog::Init(QuestLog *this,INetPacket *param_1,Hero *param_2,uint param_3,uint param_4)

{
  QuestLog *pQVar1;
  QuestLog QVar2;
  char cVar3;
  undefined *puVar4;
  QuestLog QVar5;
  undefined4 uVar6;
  QuestLog *this_00;
  INetPacket *pIVar7;
  uint uVar8;
  ulong uVar9;
  ulong uVar10;
  ulong uVar11;
  long lVar12;
  QuestLog *pQVar13;
  ulong uVar14;
  ulong uVar15;
  long lVar16;
  undefined4 uVar17;
  long lVar18;
  undefined4 uVar19;
  long lVar20;
  long lVar21;
  undefined8 uVar22;
  undefined8 uVar23;
  undefined8 uVar24;
  undefined8 uVar25;
  undefined1 auVar26 [16];
  undefined4 local_1080 [4];
  undefined1 auStack_1070 [4096];
  long local_70;
  
  auVar26 = (*(code *)PTR____chkstk_darwin_100f7c490)();
  pIVar7 = auVar26._8_8_;
  this_00 = auVar26._0_8_;
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  this_00[0x3b9] = (QuestLog)0x0;
  *(uint *)(this_00 + 0xc) = param_3;
  *(undefined4 *)(this_00 + 0xb8) = 0;
  lVar18 = 0x40;
  do {
    if (*(long **)(this_00 + lVar18) != (long *)0x0) {
      (**(code **)(**(long **)(this_00 + lVar18) + 8))();
      *(undefined8 *)(this_00 + lVar18) = 0;
    }
    lVar18 = lVar18 + 8;
  } while (lVar18 != 0xb8);
  *(undefined8 *)(this_00 + 0x28) = 0;
  *(undefined8 *)(this_00 + 0x20) = 0;
  *(undefined8 *)(this_00 + 0x38) = 0;
  *(undefined8 *)(this_00 + 0x30) = 0;
  *(undefined8 *)(this_00 + 0x18) = 0;
  *(undefined8 *)(this_00 + 0x10) = 0;
  uVar9 = *(ulong *)(pIVar7 + 0x18);
  uVar11 = uVar9 + 4;
  uVar14 = *(ulong *)(pIVar7 + 0x28);
  if (uVar11 <= uVar14) {
    *(undefined4 *)(this_00 + 0x3ac) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + uVar9);
    lVar18 = *(long *)(pIVar7 + 0x18);
    uVar9 = lVar18 + 4;
    *(ulong *)(pIVar7 + 0x18) = uVar9;
    uVar14 = *(ulong *)(pIVar7 + 0x28);
    uVar11 = lVar18 + 8;
  }
  if (uVar11 <= uVar14) {
    *(undefined4 *)(this_00 + 0x3b0) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + uVar9);
    uVar9 = *(long *)(pIVar7 + 0x18) + 4;
    *(ulong *)(pIVar7 + 0x18) = uVar9;
    uVar14 = *(ulong *)(pIVar7 + 0x28);
  }
  if (uVar9 + 1 <= uVar14) {
    this_00[0x3b8] = *(QuestLog *)(*(long *)(pIVar7 + 0x10) + uVar9);
    uVar9 = *(long *)(pIVar7 + 0x18) + 1;
    *(ulong *)(pIVar7 + 0x18) = uVar9;
    uVar14 = *(ulong *)(pIVar7 + 0x28);
  }
  uVar11 = uVar9 + 4;
  if (uVar11 <= uVar14) {
    *(undefined4 *)(this_00 + 0x3b4) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + uVar9);
    lVar18 = *(long *)(pIVar7 + 0x18);
    uVar9 = lVar18 + 4;
    *(ulong *)(pIVar7 + 0x18) = uVar9;
    uVar14 = *(ulong *)(pIVar7 + 0x28);
    uVar11 = lVar18 + 8;
  }
  if (uVar11 <= uVar14) {
    *(undefined4 *)(this_00 + 0xc4) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + uVar9);
    uVar9 = *(long *)(pIVar7 + 0x18) + 4;
    *(ulong *)(pIVar7 + 0x18) = uVar9;
    uVar14 = *(ulong *)(pIVar7 + 0x28);
  }
  uVar11 = uVar9 + 1;
  if (uVar14 < uVar11) {
    QVar5 = (QuestLog)0x0;
    uVar11 = uVar9;
  }
  else {
    cVar3 = *(char *)(*(long *)(pIVar7 + 0x10) + uVar9);
    *(ulong *)(pIVar7 + 0x18) = uVar11;
    QVar5 = (QuestLog)(cVar3 == '\x01');
  }
  uVar9 = uVar11 + 4;
  if (uVar14 < uVar9) {
    uVar6 = 0;
    uVar10 = uVar11;
    uVar15 = uVar9;
    if (uVar14 < uVar9) goto LAB_1000f4414;
LAB_1000f43cc:
    uVar11 = uVar15;
    uVar17 = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + uVar10);
    *(ulong *)(pIVar7 + 0x18) = uVar11;
    uVar15 = uVar11 + 4;
    if (uVar14 < uVar15) goto LAB_1000f4424;
LAB_1000f43e8:
    uVar19 = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + uVar11);
    *(ulong *)(pIVar7 + 0x18) = uVar15;
  }
  else {
    uVar6 = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + uVar11);
    *(ulong *)(pIVar7 + 0x18) = uVar9;
    uVar15 = uVar11 + 8;
    uVar11 = uVar9;
    uVar10 = uVar9;
    if (uVar15 <= uVar14) goto LAB_1000f43cc;
LAB_1000f4414:
    uVar17 = 0;
    if (uVar15 <= uVar14) goto LAB_1000f43e8;
LAB_1000f4424:
    uVar19 = 0;
  }
  puVar4 = PTR_m_curLang_100f7d5a8;
  CDbStringMgr<String_Quest>::GetUtf8String
            (uVar6,auStack_1070,*(undefined4 *)PTR_m_curLang_100f7d5a8);
  std::string::assign((char *)(this_00 + 0xd0));
  CDbStringMgr<String_Quest>::GetUtf8String(uVar17,auStack_1070,*(undefined4 *)puVar4);
  std::string::assign((char *)(this_00 + 0xe8));
  CDbStringMgr<String_Quest>::GetUtf8String(uVar19,auStack_1070,*(undefined4 *)puVar4);
  std::string::assign((char *)(this_00 + 0x100));
  lVar18 = 0;
  lVar20 = 600;
  lVar21 = 0x178;
  do {
    lVar12 = *(long *)(pIVar7 + 0x18);
    uVar11 = lVar12 + 4;
    uVar9 = *(ulong *)(pIVar7 + 0x28);
    if (uVar9 < uVar11) {
      if (uVar11 <= uVar9) goto LAB_1000f4538;
LAB_1000f44ac:
      if (uVar11 <= uVar9) goto LAB_1000f4564;
LAB_1000f44b4:
      if (uVar11 <= uVar9) goto LAB_1000f4590;
LAB_1000f44bc:
      if (uVar11 <= uVar9) goto LAB_1000f45bc;
LAB_1000f44c4:
      if (uVar11 <= uVar9) goto LAB_1000f45e8;
LAB_1000f44cc:
      if (uVar11 <= uVar9) goto LAB_1000f4614;
LAB_1000f44d4:
      if (uVar11 <= uVar9) goto LAB_1000f463c;
LAB_1000f44dc:
      if (uVar11 <= uVar9) goto LAB_1000f4668;
LAB_1000f44e4:
      if (uVar11 <= uVar9) goto LAB_1000f4694;
LAB_1000f44ec:
      if (uVar11 <= uVar9) goto LAB_1000f46c0;
LAB_1000f44f4:
      if (uVar11 <= uVar9) goto LAB_1000f46ec;
LAB_1000f44fc:
      if (uVar11 <= uVar9) goto LAB_1000f4718;
LAB_1000f4504:
      uVar6 = *(undefined4 *)((long)local_1080 + lVar18);
    }
    else {
      *(undefined4 *)(this_00 + lVar18 + 0x10) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12);
      lVar16 = *(long *)(pIVar7 + 0x18);
      lVar12 = lVar16 + 4;
      *(long *)(pIVar7 + 0x18) = lVar12;
      uVar9 = *(ulong *)(pIVar7 + 0x28);
      uVar11 = lVar16 + 8;
      if (uVar9 < uVar11) goto LAB_1000f44ac;
LAB_1000f4538:
      *(undefined4 *)(this_00 + lVar18 + 0x30) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12);
      lVar16 = *(long *)(pIVar7 + 0x18);
      lVar12 = lVar16 + 4;
      *(long *)(pIVar7 + 0x18) = lVar12;
      uVar9 = *(ulong *)(pIVar7 + 0x28);
      uVar11 = lVar16 + 8;
      if (uVar9 < uVar11) goto LAB_1000f44b4;
LAB_1000f4564:
      *(undefined4 *)(this_00 + lVar18 + 0x20) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12);
      lVar16 = *(long *)(pIVar7 + 0x18);
      lVar12 = lVar16 + 4;
      *(long *)(pIVar7 + 0x18) = lVar12;
      uVar9 = *(ulong *)(pIVar7 + 0x28);
      uVar11 = lVar16 + 8;
      if (uVar9 < uVar11) goto LAB_1000f44bc;
LAB_1000f4590:
      *(undefined4 *)(this_00 + lVar18 + 0x238) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12)
      ;
      lVar16 = *(long *)(pIVar7 + 0x18);
      lVar12 = lVar16 + 4;
      *(long *)(pIVar7 + 0x18) = lVar12;
      uVar9 = *(ulong *)(pIVar7 + 0x28);
      uVar11 = lVar16 + 8;
      if (uVar9 < uVar11) goto LAB_1000f44c4;
LAB_1000f45bc:
      *(undefined4 *)(this_00 + lVar18 + 0x248) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12)
      ;
      lVar16 = *(long *)(pIVar7 + 0x18);
      lVar12 = lVar16 + 4;
      *(long *)(pIVar7 + 0x18) = lVar12;
      uVar9 = *(ulong *)(pIVar7 + 0x28);
      uVar11 = lVar16 + 8;
      if (uVar9 < uVar11) goto LAB_1000f44cc;
LAB_1000f45e8:
      *(undefined4 *)(this_00 + lVar18 + 0x2b8) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12)
      ;
      lVar16 = *(long *)(pIVar7 + 0x18);
      lVar12 = lVar16 + 4;
      *(long *)(pIVar7 + 0x18) = lVar12;
      uVar9 = *(ulong *)(pIVar7 + 0x28);
      uVar11 = lVar16 + 8;
      if (uVar9 < uVar11) goto LAB_1000f44d4;
LAB_1000f4614:
      *(undefined4 *)(this_00 + lVar20) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12);
      lVar16 = *(long *)(pIVar7 + 0x18);
      lVar12 = lVar16 + 4;
      *(long *)(pIVar7 + 0x18) = lVar12;
      uVar9 = *(ulong *)(pIVar7 + 0x28);
      uVar11 = lVar16 + 8;
      if (uVar9 < uVar11) goto LAB_1000f44dc;
LAB_1000f463c:
      *(undefined4 *)(this_00 + lVar20 + 4) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12);
      lVar16 = *(long *)(pIVar7 + 0x18);
      lVar12 = lVar16 + 4;
      *(long *)(pIVar7 + 0x18) = lVar12;
      uVar9 = *(ulong *)(pIVar7 + 0x28);
      uVar11 = lVar16 + 8;
      if (uVar9 < uVar11) goto LAB_1000f44e4;
LAB_1000f4668:
      *(undefined4 *)(this_00 + lVar20 + 8) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12);
      lVar16 = *(long *)(pIVar7 + 0x18);
      lVar12 = lVar16 + 4;
      *(long *)(pIVar7 + 0x18) = lVar12;
      uVar9 = *(ulong *)(pIVar7 + 0x28);
      uVar11 = lVar16 + 8;
      if (uVar9 < uVar11) goto LAB_1000f44ec;
LAB_1000f4694:
      *(undefined4 *)(this_00 + lVar20 + 0xc) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12);
      lVar16 = *(long *)(pIVar7 + 0x18);
      lVar12 = lVar16 + 4;
      *(long *)(pIVar7 + 0x18) = lVar12;
      uVar9 = *(ulong *)(pIVar7 + 0x28);
      uVar11 = lVar16 + 8;
      if (uVar9 < uVar11) goto LAB_1000f44f4;
LAB_1000f46c0:
      *(undefined4 *)(this_00 + lVar18 + 0x2a8) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12)
      ;
      lVar16 = *(long *)(pIVar7 + 0x18);
      lVar12 = lVar16 + 4;
      *(long *)(pIVar7 + 0x18) = lVar12;
      uVar9 = *(ulong *)(pIVar7 + 0x28);
      uVar11 = lVar16 + 8;
      if (uVar9 < uVar11) goto LAB_1000f44fc;
LAB_1000f46ec:
      *(undefined4 *)(this_00 + lVar18 + 0x298) = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12)
      ;
      lVar16 = *(long *)(pIVar7 + 0x18);
      lVar12 = lVar16 + 4;
      *(long *)(pIVar7 + 0x18) = lVar12;
      uVar11 = lVar16 + 8;
      if (*(ulong *)(pIVar7 + 0x28) < uVar11) goto LAB_1000f4504;
LAB_1000f4718:
      uVar6 = *(undefined4 *)(*(long *)(pIVar7 + 0x10) + lVar12);
      *(undefined4 *)((long)local_1080 + lVar18) = uVar6;
      *(ulong *)(pIVar7 + 0x18) = uVar11;
    }
    CDbStringMgr<String_Quest>::GetUtf8String(uVar6,auStack_1070,*(undefined4 *)puVar4);
    std::string::assign((char *)(this_00 + lVar21));
    lVar18 = lVar18 + 4;
    lVar20 = lVar20 + 0x10;
    lVar21 = lVar21 + 0x18;
  } while (lVar18 != 0x10);
  if (*(long *)(pIVar7 + 0x18) + 4U <= *(ulong *)(pIVar7 + 0x28)) {
    *(undefined4 *)(this_00 + 0xc0) =
         *(undefined4 *)(*(long *)(pIVar7 + 0x10) + *(long *)(pIVar7 + 0x18));
    *(long *)(pIVar7 + 0x18) = *(long *)(pIVar7 + 0x18) + 4;
  }
  LoadQuestItems(this_00,pIVar7);
  pQVar1 = this_00 + 0x2e4;
  lVar18 = *(long *)(pIVar7 + 0x18);
  if (lVar18 + 1U <= *(ulong *)(pIVar7 + 0x28)) {
    this_00[0x2c9] = *(QuestLog *)(*(long *)(pIVar7 + 0x10) + lVar18);
    lVar18 = *(long *)(pIVar7 + 0x18) + 1;
    *(long *)(pIVar7 + 0x18) = lVar18;
  }
  if (this_00[0x2c9] != (QuestLog)0x0) {
    FUN_1000f4b64(pIVar7,pQVar1);
    lVar18 = *(long *)(pIVar7 + 0x18);
  }
  if (lVar18 + 1U <= *(ulong *)(pIVar7 + 0x28)) {
    this_00[0x2ca] = *(QuestLog *)(*(long *)(pIVar7 + 0x10) + lVar18);
    lVar18 = *(long *)(pIVar7 + 0x18) + 1;
    *(long *)(pIVar7 + 0x18) = lVar18;
  }
  if (this_00[0x2ca] != (QuestLog)0x0) {
    FUN_1000f4b64(pIVar7,this_00 + 0x30c);
    lVar18 = *(long *)(pIVar7 + 0x18);
  }
  if (lVar18 + 1U <= *(ulong *)(pIVar7 + 0x28)) {
    this_00[0x2cb] = *(QuestLog *)(*(long *)(pIVar7 + 0x10) + lVar18);
    lVar18 = *(long *)(pIVar7 + 0x18) + 1;
    *(long *)(pIVar7 + 0x18) = lVar18;
  }
  if (this_00[0x2cb] != (QuestLog)0x0) {
    FUN_1000f4b64(pIVar7,this_00 + 0x334);
    lVar18 = *(long *)(pIVar7 + 0x18);
  }
  if (lVar18 + 1U <= *(ulong *)(pIVar7 + 0x28)) {
    this_00[0x2cc] = *(QuestLog *)(*(long *)(pIVar7 + 0x10) + lVar18);
    *(long *)(pIVar7 + 0x18) = *(long *)(pIVar7 + 0x18) + 1;
  }
  if (this_00[0x2cc] != (QuestLog)0x0) {
    FUN_1000f4b64(pIVar7,this_00 + 0x35c);
  }
  if (this_00[0x2c9] == (QuestLog)0x0) {
    if (this_00[0x2ca] == (QuestLog)0x0) {
      if (this_00[0x2cb] == (QuestLog)0x0) {
        if (this_00[0x2cc] == (QuestLog)0x0) goto LAB_1000f4954;
        lVar18 = 3;
      }
      else {
        lVar18 = 2;
      }
    }
    else {
      lVar18 = 1;
    }
    pQVar13 = pQVar1 + lVar18 * 0x28;
    uVar22 = *(undefined8 *)pQVar13;
    uVar24 = *(undefined8 *)(pQVar13 + 0x18);
    uVar23 = *(undefined8 *)(pQVar13 + 0x10);
    *(undefined8 *)(this_00 + 0x2ec) = *(undefined8 *)(pQVar13 + 8);
    *(undefined8 *)pQVar1 = uVar22;
    *(undefined8 *)(this_00 + 0x2fc) = uVar24;
    *(undefined8 *)(this_00 + 0x2f4) = uVar23;
    *(undefined8 *)(this_00 + 0x304) = *(undefined8 *)(pQVar13 + 0x20);
    this_00[0x2c9] = (QuestLog)0x0;
    QVar2 = this_00[0x2ca];
    pQVar1 = pQVar13;
  }
  else {
    QVar2 = this_00[0x2ca];
  }
  if (QVar2 == (QuestLog)0x0) {
    uVar23 = *(undefined8 *)(pQVar1 + 8);
    uVar22 = *(undefined8 *)pQVar1;
    uVar25 = *(undefined8 *)(pQVar1 + 0x18);
    uVar24 = *(undefined8 *)(pQVar1 + 0x10);
    *(undefined8 *)(this_00 + 0x32c) = *(undefined8 *)(pQVar1 + 0x20);
    *(undefined8 *)(this_00 + 0x314) = uVar23;
    *(undefined8 *)(this_00 + 0x30c) = uVar22;
    *(undefined8 *)(this_00 + 0x324) = uVar25;
    *(undefined8 *)(this_00 + 0x31c) = uVar24;
    if (this_00[0x2cb] != (QuestLog)0x0) goto LAB_1000f48a8;
LAB_1000f4924:
    uVar23 = *(undefined8 *)(pQVar1 + 8);
    uVar22 = *(undefined8 *)pQVar1;
    uVar25 = *(undefined8 *)(pQVar1 + 0x18);
    uVar24 = *(undefined8 *)(pQVar1 + 0x10);
    *(undefined8 *)(this_00 + 0x354) = *(undefined8 *)(pQVar1 + 0x20);
    *(undefined8 *)(this_00 + 0x33c) = uVar23;
    *(undefined8 *)(this_00 + 0x334) = uVar22;
    *(undefined8 *)(this_00 + 0x34c) = uVar25;
    *(undefined8 *)(this_00 + 0x344) = uVar24;
    QVar2 = this_00[0x2cc];
  }
  else {
    if (this_00[0x2cb] == (QuestLog)0x0) goto LAB_1000f4924;
LAB_1000f48a8:
    QVar2 = this_00[0x2cc];
  }
  if (QVar2 == (QuestLog)0x0) {
    uVar23 = *(undefined8 *)(pQVar1 + 8);
    uVar22 = *(undefined8 *)pQVar1;
    uVar25 = *(undefined8 *)(pQVar1 + 0x18);
    uVar24 = *(undefined8 *)(pQVar1 + 0x10);
    *(undefined8 *)(this_00 + 0x37c) = *(undefined8 *)(pQVar1 + 0x20);
    *(undefined8 *)(this_00 + 0x364) = uVar23;
    *(undefined8 *)(this_00 + 0x35c) = uVar22;
    *(undefined8 *)(this_00 + 0x374) = uVar25;
    *(undefined8 *)(this_00 + 0x36c) = uVar24;
  }
LAB_1000f4954:
  this_00[0x2cd] = (QuestLog)0x0;
  *(undefined4 *)(this_00 + 0x2d4) = 0;
  uVar8 = *(uint *)(this_00 + 0x248);
  if (((((uVar8 == 0) && (uVar8 = *(uint *)(this_00 + 0x298), uVar8 == 0)) &&
       (uVar8 = *(uint *)(this_00 + 0x2a8), uVar8 == 0)) &&
      (uVar8 = *(uint *)(this_00 + 0x2b8), uVar8 == 0)) ||
     (((*(uint *)(this_00 + 0x2d4) = uVar8, uVar8 <= *(uint *)(this_00 + 0x10) ||
       (uVar8 <= *(uint *)(this_00 + 0x30))) || (uVar8 <= *(uint *)(this_00 + 0x20))))) {
    this_00[0x2cd] = (QuestLog)0x1;
  }
  this_00[0x2ce] = (QuestLog)0x0;
  *(undefined4 *)(this_00 + 0x2d8) = 0;
  uVar8 = *(uint *)(this_00 + 0x24c);
  if ((((uVar8 == 0) && (uVar8 = *(uint *)(this_00 + 0x29c), uVar8 == 0)) &&
      ((uVar8 = *(uint *)(this_00 + 0x2ac), uVar8 == 0 &&
       (uVar8 = *(uint *)(this_00 + 700), uVar8 == 0)))) ||
     (((*(uint *)(this_00 + 0x2d8) = uVar8, uVar8 <= *(uint *)(this_00 + 0x14) ||
       (uVar8 <= *(uint *)(this_00 + 0x34))) || (uVar8 <= *(uint *)(this_00 + 0x24))))) {
    this_00[0x2ce] = (QuestLog)0x1;
  }
  this_00[0x2cf] = (QuestLog)0x0;
  *(undefined4 *)(this_00 + 0x2dc) = 0;
  uVar8 = *(uint *)(this_00 + 0x250);
  if ((((uVar8 == 0) && (uVar8 = *(uint *)(this_00 + 0x2a0), uVar8 == 0)) &&
      ((uVar8 = *(uint *)(this_00 + 0x2b0), uVar8 == 0 &&
       (uVar8 = *(uint *)(this_00 + 0x2c0), uVar8 == 0)))) ||
     (((*(uint *)(this_00 + 0x2dc) = uVar8, uVar8 <= *(uint *)(this_00 + 0x18) ||
       (uVar8 <= *(uint *)(this_00 + 0x38))) || (uVar8 <= *(uint *)(this_00 + 0x28))))) {
    this_00[0x2cf] = (QuestLog)0x1;
  }
  this_00[0x2d0] = (QuestLog)0x0;
  *(undefined4 *)(this_00 + 0x2e0) = 0;
  uVar8 = *(uint *)(this_00 + 0x254);
  if ((((((uVar8 == 0) && (uVar8 = *(uint *)(this_00 + 0x2a4), uVar8 == 0)) &&
        (uVar8 = *(uint *)(this_00 + 0x2b4), uVar8 == 0)) &&
       (uVar8 = *(uint *)(this_00 + 0x2c4), uVar8 == 0)) ||
      ((*(uint *)(this_00 + 0x2e0) = uVar8, uVar8 <= *(uint *)(this_00 + 0x1c) ||
       (uVar8 <= *(uint *)(this_00 + 0x3c))))) || (uVar8 <= *(uint *)(this_00 + 0x2c))) {
    this_00[0x2d0] = (QuestLog)0x1;
  }
  if (*(ulong *)(pIVar7 + 0x28) < *(long *)(pIVar7 + 0x18) + 1U) {
    QVar2 = this_00[0x2c8];
  }
  else {
    QVar2 = *(QuestLog *)(*(long *)(pIVar7 + 0x10) + *(long *)(pIVar7 + 0x18));
    this_00[0x2c8] = QVar2;
    *(long *)(pIVar7 + 0x18) = *(long *)(pIVar7 + 0x18) + 1;
  }
  if (QVar2 != (QuestLog)0x0) {
    FUN_1000f4b64(pIVar7,this_00 + 900);
  }
  this_00[10] = QVar5;
  *(Hero **)this_00 = param_2;
  *(uint *)(this_00 + 200) = param_4;
  this_00[8] = (QuestLog)0x1;
  Hero::AddQuestLog(param_2,param_4,this_00);
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_70) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
