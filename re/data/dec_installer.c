// ==== FUN_100bfb470 @ 100bfb470 ====

/* WARNING: Function: _objc_autorelease replaced with injection: _objc_retain_fixup */

void FUN_100bfb470(long param_1)

{
  bool bVar1;
  ID self;
  bool bVar2;
  undefined *self_00;
  int iVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  ulong uVar6;
  ID IVar7;
  ID IVar8;
  long lVar9;
  ID IVar10;
  ID IVar11;
  long lVar12;
  ID IVar13;
  char *pcVar14;
  ID IVar15;
  char *pcVar16;
  ID IVar17;
  ID IVar18;
  long lVar19;
  ID IVar20;
  ID IVar21;
  cfstringStruct *pcVar22;
  int local_314;
  ID local_308;
  ID local_300;
  ID local_2f0;
  undefined *local_2c8;
  undefined8 local_2c0;
  code *local_2b8;
  undefined *puStack_2b0;
  undefined8 local_2a8;
  ID IStack_2a0;
  cfstringStruct *local_298;
  undefined8 local_290;
  long lStack_288;
  long *local_280;
  undefined8 uStack_278;
  undefined8 local_270;
  undefined8 uStack_268;
  undefined8 uStack_260;
  undefined8 uStack_258;
  stat sStack_250;
  undefined8 local_1c0;
  long lStack_1b8;
  long *local_1b0;
  undefined8 uStack_1a8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
  undefined1 auStack_178 [128];
  undefined1 auStack_f8 [128];
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar4 = _objc_autoreleasePoolPush();
  IVar17 = *(ID *)(param_1 + 0x20);
  self = *(ID *)(param_1 + 0x28);
  IVar20 = *(ID *)(param_1 + 0x30);
  uVar5 = _objc_opt_class(PTR__OBJC_CLASS___NSString_100f82f60);
  uVar6 = _objc_opt_isKindOfClass
                    (&cf_a40f029cea77c5f0081c975bc6343521439bff40fb71969077efc836f0dbcf11,uVar5);
  if (((uVar6 & 1) != 0) && (IVar7 = objc_stub::length(0x100f7b560), IVar7 == 0x40)) {
    lVar19 = 0;
    do {
      IVar7 = objc_stub::characterAtIndex_(0x100f7b560,lVar19);
      local_298 = &cf_manifest_invalid;
      if (9 < (int)IVar7 - 0x30U && 5 < (int)IVar7 - 0x61U) goto LAB_100bfbdf0;
      lVar19 = lVar19 + 1;
    } while (lVar19 != 0x40);
    if ((self != 0) && (IVar7 = objc_stub::length(self), IVar7 < 0x40001)) {
      IVar7 = FUN_100bfd110(self);
      IVar7 = objc_stub::isEqualToString_
                        (IVar7,&cf_a40f029cea77c5f0081c975bc6343521439bff40fb71969077efc836f0dbcf11)
      ;
      if ((int)IVar7 != 0) {
        IVar7 = NSJSONSerialization::JSONObjectWithData_options_error_
                          ((ID)PTR__OBJC_CLASS___NSJSONSerialization_100f830d0,self,0,0);
        uVar5 = _objc_opt_class(PTR__OBJC_CLASS___NSDictionary_100f82fe8);
        uVar6 = _objc_opt_isKindOfClass(IVar7,uVar5);
        if ((uVar6 & 1) != 0) {
          IVar8 = NSJSONSerialization::objectForKeyedSubscript_(IVar7,&cf_schema);
          uVar5 = _objc_opt_class(PTR__OBJC_CLASS___NSNumber_100f82ff0);
          uVar6 = _objc_opt_isKindOfClass(IVar8,uVar5);
          if ((uVar6 & 1) != 0) {
            NSJSONSerialization::objectForKeyedSubscript_(IVar7,&cf_schema);
            lVar19 = _CFGetTypeID();
            lVar9 = _CFBooleanGetTypeID();
            if (lVar19 != lVar9) {
              IVar8 = NSJSONSerialization::objectForKeyedSubscript_(IVar7,&cf_schema);
              IVar8 = NSJSONSerialization::isEqualToNumber_
                                (IVar8,&PTR__OBJC_CLASS___NSConstantIntegerNumber_100f7ba88);
              if ((int)IVar8 != 0) {
                IVar8 = NSJSONSerialization::objectForKeyedSubscript_(IVar7,&cf_files);
                uVar5 = _objc_opt_class(PTR__OBJC_CLASS___NSArray_100f83130);
                uVar6 = _objc_opt_isKindOfClass(IVar8,uVar5);
                if ((uVar6 & 1) != 0) {
                  IVar8 = NSJSONSerialization::objectForKeyedSubscript_(IVar7,&cf_files);
                  IVar7 = NSJSONSerialization::objectForKeyedSubscript_
                                    (IVar7,&cf_reuseFromManifestSHA256);
                  if ((((IVar7 == 0) ||
                       ((iVar3 = FUN_100bfd088(IVar7), iVar3 != 0 &&
                        (IVar10 = NSJSONSerialization::isEqualToString_
                                            (IVar7,&
                                                  cf_a40f029cea77c5f0081c975bc6343521439bff40fb71969077efc836f0dbcf11
                                            ), (IVar10 & 1) == 0)))) &&
                      (IVar10 = NSJSONSerialization::count(IVar8), IVar10 != 0)) &&
                     (IVar10 = NSJSONSerialization::count(IVar8), IVar10 < 0x1001)) {
                    IVar10 = NSMutableSet::set((ID)PTR__OBJC_CLASS___NSMutableSet_100f83138);
                    lStack_1b8 = 0;
                    local_1c0 = 0;
                    uStack_1a8 = 0;
                    local_1b0 = (long *)0x0;
                    uStack_198 = 0;
                    local_1a0 = 0;
                    uStack_188 = 0;
                    uStack_190 = 0;
                    local_2f0 = NSJSONSerialization::countByEnumeratingWithState_objects_count_
                                          (IVar8,&local_1c0,auStack_f8,0x10);
                    if (local_2f0 != 0) {
                      lVar19 = *local_1b0;
                      do {
                        IVar18 = 0;
                        do {
                          if (*local_1b0 != lVar19) {
                            _objc_enumerationMutation(IVar8);
                          }
                          IVar21 = *(ID *)(lStack_1b8 + IVar18 * 8);
                          uVar5 = _objc_opt_class(PTR__OBJC_CLASS___NSDictionary_100f82fe8);
                          uVar6 = _objc_opt_isKindOfClass(IVar21,uVar5);
                          local_298 = &cf_manifest_invalid;
                          if ((uVar6 & 1) == 0) goto LAB_100bfbdf0;
                          objc_stub::objectForKeyedSubscript_(IVar21,&cf_path);
                          iVar3 = FUN_100bfd208();
                          local_298 = &cf_manifest_invalid;
                          if (iVar3 == 0) goto LAB_100bfbdf0;
                          objc_stub::objectForKeyedSubscript_(IVar21,&cf_sha256);
                          iVar3 = FUN_100bfd088();
                          if (iVar3 == 0) goto LAB_100bfbdf0;
                          IVar11 = objc_stub::objectForKeyedSubscript_(IVar21,&cf_bytes);
                          uVar5 = _objc_opt_class(PTR__OBJC_CLASS___NSNumber_100f82ff0);
                          uVar6 = _objc_opt_isKindOfClass(IVar11,uVar5);
                          if ((uVar6 & 1) == 0) goto LAB_100bfbdf0;
                          objc_stub::objectForKeyedSubscript_(IVar21,&cf_bytes);
                          lVar9 = _CFGetTypeID();
                          lVar12 = _CFBooleanGetTypeID();
                          if (lVar9 == lVar12) goto LAB_100bfbdf0;
                          IVar11 = objc_stub::objectForKeyedSubscript_(IVar21,&cf_bytes);
                          IVar11 = objc_stub::longLongValue(IVar11);
                          if ((long)IVar11 < 1) goto LAB_100bfbdf0;
                          IVar11 = objc_stub::objectForKeyedSubscript_(IVar21,&cf_bytes);
                          self_00 = PTR__OBJC_CLASS___NSNumber_100f82ff0;
                          IVar13 = objc_stub::objectForKeyedSubscript_(IVar21);
                          IVar13 = objc_stub::unsignedLongLongValue(IVar13);
                          IVar13 = NSNumber::numberWithUnsignedLongLong_((ID)self_00,IVar13);
                          IVar11 = objc_stub::isEqualToNumber_(IVar11,IVar13);
                          if ((int)IVar11 == 0) goto LAB_100bfbdf0;
                          IVar21 = objc_stub::objectForKeyedSubscript_(IVar21,&cf_path);
                          IVar21 = objc_stub::lowercaseString(IVar21);
                          IVar11 = NSMutableSet::containsObject_(IVar10,IVar21);
                          if ((IVar11 & 1) != 0) goto LAB_100bfbdf0;
                          NSMutableSet::addObject_(IVar10,IVar21);
                          IVar18 = IVar18 + 1;
                        } while (local_2f0 != IVar18);
                        local_2f0 = NSJSONSerialization::countByEnumeratingWithState_objects_count_
                                              (IVar8,&local_1c0,auStack_f8,0x10);
                      } while (local_2f0 != 0);
                    }
                    uVar5 = _objc_opt_class(PTR__OBJC_CLASS___NSString_100f82f60);
                    uVar6 = _objc_opt_isKindOfClass(IVar20,uVar5);
                    if (((uVar6 & 1) != 0) &&
                       (IVar10 = objc_stub::isAbsolutePath(IVar20), (int)IVar10 != 0)) {
                      IVar10 = NSFileManager::defaultManager
                                         ((ID)PTR__OBJC_CLASS___NSFileManager_100f83110);
                      IVar18 = NSFileManager::
                               createDirectoryAtPath_withIntermediateDirectories_attributes_error_
                                         (IVar10,IVar20,1,0,0);
                      if (((int)IVar18 != 0) &&
                         ((iVar3 = FUN_100bfd40c(IVar20), iVar3 != 0 &&
                          (iVar3 = FUN_100bfd448(IVar20,&cf_ONHMAssetSets), iVar3 != 0)))) {
                        IVar18 = objc_stub::stringByAppendingPathComponent_
                                           (IVar20,&cf_ONHMAssetSets);
                        iVar3 = FUN_100bfd448(IVar18,&
                                                  cf_a40f029cea77c5f0081c975bc6343521439bff40fb71969077efc836f0dbcf11
                                             );
                        local_298 = &cf_storage_unavailable;
                        if (iVar3 == 0) {
LAB_100bfbdf0:
                          IVar18 = 0;
                          goto LAB_100bfb6a8;
                        }
                        IVar18 = objc_stub::stringByAppendingPathComponent_
                                           (IVar20,&cf_ONHMAssetSets);
                        IVar18 = objc_stub::stringByAppendingPathComponent_
                                           (IVar18,&
                                                  cf_a40f029cea77c5f0081c975bc6343521439bff40fb71969077efc836f0dbcf11
                                           );
                        if (IVar7 == 0) {
LAB_100bfba2c:
                          local_308 = 0;
                        }
                        else {
                          IVar20 = objc_stub::stringByAppendingPathComponent_
                                             (IVar20,&cf_ONHMAssetSets);
                          IVar20 = objc_stub::stringByAppendingPathComponent_(IVar20,IVar7);
                          iVar3 = FUN_100bfd40c();
                          if (iVar3 == 0) goto LAB_100bfba2c;
                          IVar21 = objc_stub::stringByAppendingPathComponent_
                                             (IVar20,&cf_ONHMAssetManifest_json);
                          pcVar14 = (char *)objc_stub::fileSystemRepresentation(IVar21);
                          iVar3 = _lstat(pcVar14,&sStack_250);
                          if (iVar3 != 0) goto LAB_100bfba2c;
                          local_308 = 0;
                          if (((short)sStack_250.st_mode < -0x7000) &&
                             (sStack_250.st_size - 1U >> 0x12 == 0)) {
                            IVar21 = NSData::dataWithContentsOfFile_
                                               ((ID)PTR__OBJC_CLASS___NSData_100f83098,IVar21);
                            if (IVar21 == 0) goto LAB_100bfba2c;
                            IVar21 = FUN_100bfd110();
                            IVar7 = objc_stub::isEqualToString_(IVar21,IVar7);
                            local_308 = IVar20;
                            if ((int)IVar7 == 0) {
                              local_308 = 0;
                            }
                          }
                        }
                        IVar20 = NSURL::fileURLWithPath_
                                           ((ID)PTR__OBJC_CLASS___NSURL_100f830a0,IVar18);
                        NSURL::setResourceValue_forKey_error_
                                  (IVar20,PTR____kCFBooleanTrue_100f7bf70,
                                   *(undefined8 *)PTR__NSURLIsExcludedFromBackupKey_100f7bf58,0);
                        lStack_288 = 0;
                        local_290 = 0;
                        uStack_278 = 0;
                        local_280 = (long *)0x0;
                        uStack_268 = 0;
                        local_270 = 0;
                        uStack_258 = 0;
                        uStack_260 = 0;
                        local_300 = NSJSONSerialization::countByEnumeratingWithState_objects_count_
                                              (IVar8,&local_290,auStack_178,0x10);
                        if (local_300 != 0) {
                          lVar19 = *local_280;
                          do {
                            IVar20 = 0;
                            do {
                              if (*local_280 != lVar19) {
                                _objc_enumerationMutation(IVar8);
                              }
                              IVar7 = *(ID *)(lStack_288 + IVar20 * 8);
                              uVar5 = _objc_autoreleasePoolPush();
                              uVar6 = FUN_100bfd5f4(IVar18,IVar7);
                              if ((uVar6 & 1) == 0) {
                                uVar6 = FUN_100bfd5f4(IVar17,IVar7);
                                if ((uVar6 & 1) == 0) {
                                  if ((local_308 == 0) ||
                                     (uVar6 = FUN_100bfd5f4(local_308,IVar7), (uVar6 & 1) == 0))
                                  goto LAB_100bfbb40;
                                  bVar2 = false;
                                  local_314 = -1;
                                  IVar21 = local_308;
LAB_100bfbb98:
                                  IVar11 = objc_stub::objectForKeyedSubscript_(IVar7,&cf_path);
                                  IVar13 = objc_stub::stringByDeletingLastPathComponent(IVar11);
                                  IVar15 = objc_stub::length(IVar13);
                                  if (((IVar15 == 0) ||
                                      (IVar15 = objc_stub::isEqualToString_(IVar13,&cf__),
                                      (IVar15 & 1) != 0)) ||
                                     (uVar6 = FUN_100bfd448(IVar18,IVar13), (uVar6 & 1) != 0)) {
                                    IVar13 = objc_stub::stringByAppendingPathComponent_
                                                       (IVar18,IVar11);
                                    IVar15 = NSUUID::UUID((ID)PTR__OBJC_CLASS___NSUUID_100f83140);
                                    NSUUID::UUIDString(IVar15);
                                    IVar15 = objc_stub::stringByAppendingFormat_
                                                       (IVar13,&cf__partial___);
                                    IVar11 = objc_stub::stringByAppendingPathComponent_
                                                       (IVar21,IVar11);
                                    bVar1 = false;
                                    if (IVar21 == local_308) {
                                      bVar1 = (bool)(bVar2 ^ 1);
                                    }
                                    if (bVar1) {
                                      pcVar14 = (char *)objc_stub::fileSystemRepresentation(IVar11);
                                      pcVar16 = (char *)objc_stub::fileSystemRepresentation(IVar15);
                                      iVar3 = _link(pcVar14,pcVar16);
                                      if (iVar3 != 0) goto LAB_100bfbc9c;
                                    }
                                    else if (bVar2) {
                                      IVar21 = objc_stub::objectForKeyedSubscript_(IVar7,&cf_bytes);
                                      IVar21 = objc_stub::unsignedLongLongValue(IVar21);
                                      uVar6 = FUN_100bfda10(local_314,IVar15,IVar21);
                                      if ((uVar6 & 1) == 0) {
                                        pcVar22 = &cf_resource_decompression_invalid;
                                        goto LAB_100bfbea0;
                                      }
                                    }
                                    else {
LAB_100bfbc9c:
                                      IVar21 = NSFileManager::copyItemAtPath_toPath_error_
                                                         (IVar10,IVar11,IVar15,0);
                                      if ((int)IVar21 == 0) goto LAB_100bfbe98;
                                    }
                                    IVar21 = objc_stub::mutableCopy(IVar7);
                                    IVar11 = objc_stub::length(IVar18);
                                    IVar11 = objc_stub::substringFromIndex_(IVar15,IVar11 + 1);
                                    objc_stub::setObject_forKeyedSubscript_(IVar21,IVar11,&cf_path);
                                    uVar6 = FUN_100bfd5f4(IVar18,IVar21);
                                    if ((uVar6 & 1) == 0) {
                                      if (bVar2) {
                                        pcVar14 = (char *)objc_stub::fileSystemRepresentation
                                                                    (IVar15);
                                        _unlink(pcVar14);
                                      }
                                    }
                                    else {
                                      pcVar14 = (char *)objc_stub::fileSystemRepresentation(IVar13);
                                      iVar3 = _lstat(pcVar14,&sStack_250);
                                      if (iVar3 == 0) {
                                        IVar21 = NSUUID::UUID((ID)PTR__OBJC_CLASS___NSUUID_100f83140
                                                             );
                                        NSUUID::UUIDString(IVar21);
                                        IVar21 = objc_stub::stringByAppendingFormat_
                                                           (IVar13,&cf__rejected___);
                                        pcVar14 = (char *)objc_stub::fileSystemRepresentation
                                                                    (IVar13);
                                        pcVar16 = (char *)objc_stub::fileSystemRepresentation
                                                                    (IVar21);
                                        iVar3 = _rename(pcVar14,pcVar16);
                                        if (iVar3 != 0) goto LAB_100bfbe98;
                                      }
                                      pcVar14 = (char *)objc_stub::fileSystemRepresentation(IVar15);
                                      pcVar16 = (char *)objc_stub::fileSystemRepresentation(IVar13);
                                      iVar3 = _rename(pcVar14,pcVar16);
                                      if ((iVar3 == 0) &&
                                         (iVar3 = FUN_100bfd5f4(IVar18,IVar7), iVar3 != 0))
                                      goto LAB_100bfba98;
                                    }
                                    pcVar22 = &cf_resource_copy_invalid;
                                  }
                                  else {
                                    if (-1 < local_314) {
                                      _close(local_314);
                                    }
LAB_100bfbe98:
                                    pcVar22 = &cf_storage_unavailable;
                                  }
                                }
                                else {
                                  if (IVar17 != 0) {
                                    bVar2 = false;
                                    local_314 = -1;
                                    IVar21 = IVar17;
                                    goto LAB_100bfbb98;
                                  }
LAB_100bfbb40:
                                  IVar21 = objc_stub::objectForKeyedSubscript_(IVar7,&cf_path);
                                  IVar21 = objc_stub::stringByAppendingString_(IVar21,&cf__onhmlzma)
                                  ;
                                  IVar11 = objc_stub::objectForKeyedSubscript_(IVar7,&cf_bytes);
                                  IVar11 = objc_stub::unsignedLongLongValue(IVar11);
                                  local_314 = FUN_100bfd8b8(IVar17,IVar21,IVar11);
                                  if (-1 < local_314) {
                                    bVar2 = true;
                                    IVar21 = 0;
                                    goto LAB_100bfbb98;
                                  }
                                  pcVar22 = &cf_base_resources_required;
                                }
LAB_100bfbea0:
                                _objc_autoreleasePoolPop(uVar5);
                                IVar18 = 0;
                                local_298 = pcVar22;
                                goto LAB_100bfb6a8;
                              }
LAB_100bfba98:
                              _objc_autoreleasePoolPop(uVar5);
                              IVar20 = IVar20 + 1;
                            } while (local_300 != IVar20);
                            local_300 = NSJSONSerialization::
                                        countByEnumeratingWithState_objects_count_
                                                  (IVar8,&local_290,auStack_178,0x10);
                          } while (local_300 != 0);
                        }
                        IVar17 = objc_stub::stringByAppendingPathComponent_
                                           (IVar18,&cf_ONHMAssetManifest_json);
                        IVar17 = objc_stub::writeToFile_options_error_(self,IVar17,1,0);
                        local_298 = (cfstringStruct *)0x0;
                        if ((int)IVar17 == 0) {
                          IVar18 = 0;
                          local_298 = &cf_storage_unavailable;
                        }
                        goto LAB_100bfb6a8;
                      }
                    }
                    IVar18 = 0;
                    local_298 = &cf_storage_unavailable;
                    goto LAB_100bfb6a8;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  IVar18 = 0;
  local_298 = &cf_manifest_invalid;
LAB_100bfb6a8:
  local_2c8 = PTR___NSConcreteStackBlock_100f7c480;
  local_2c0 = DAT_100e33da8;
  local_2b8 = FUN_100bfbebc;
  puStack_2b0 = &DAT_100f7a9f0;
  local_2a8 = *(undefined8 *)(param_1 + 0x38);
  IStack_2a0 = IVar18;
  _dispatch_async(PTR___dispatch_main_q_100f7c558,&local_2c8);
  _objc_autoreleasePoolPop(uVar4);
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_78) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



