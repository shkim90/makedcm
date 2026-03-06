#!/usr/bin/env python3
import pydicom
import sys

# DCM 파일 읽기
dcm_file = "/home/ubuntu/upload/output_250808.dcm"

try:
    ds = pydicom.dcmread(dcm_file)
    
    print("=" * 80)
    print("DICOM 파일 기본 정보")
    print("=" * 80)
    
    # 주요 메타데이터 출력
    print(f"\n파일 경로: {dcm_file}")
    print(f"Transfer Syntax UID: {ds.file_meta.TransferSyntaxUID if hasattr(ds, 'file_meta') else 'N/A'}")
    
    # 이미지 정보
    if hasattr(ds, 'Rows') and hasattr(ds, 'Columns'):
        print(f"\n이미지 크기: {ds.Rows} x {ds.Columns}")
    if hasattr(ds, 'BitsAllocated'):
        print(f"Bits Allocated: {ds.BitsAllocated}")
    if hasattr(ds, 'BitsStored'):
        print(f"Bits Stored: {ds.BitsStored}")
    if hasattr(ds, 'PixelRepresentation'):
        print(f"Pixel Representation: {ds.PixelRepresentation}")
    if hasattr(ds, 'SamplesPerPixel'):
        print(f"Samples Per Pixel: {ds.SamplesPerPixel}")
    
    # 픽셀 데이터 정보
    if hasattr(ds, 'PixelData'):
        print(f"\nPixel Data 크기: {len(ds.PixelData)} bytes")
    
    print("\n" + "=" * 80)
    print("전체 DICOM 태그 목록 (처음 50개)")
    print("=" * 80)
    
    # 모든 태그 출력 (처음 50개만)
    count = 0
    for elem in ds:
        if count >= 50:
            print("\n... (더 많은 태그가 있습니다)")
            break
        print(f"{elem.tag} {elem.name}: {elem.value}")
        count += 1
    
    print("\n" + "=" * 80)
    print("파일 메타 정보")
    print("=" * 80)
    if hasattr(ds, 'file_meta'):
        for elem in ds.file_meta:
            print(f"{elem.tag} {elem.name}: {elem.value}")
    
except Exception as e:
    print(f"오류 발생: {e}")
    import traceback
    traceback.print_exc()
