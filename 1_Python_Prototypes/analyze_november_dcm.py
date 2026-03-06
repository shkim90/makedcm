#!/usr/bin/env python3
import pydicom
import sys

# 11월 DCM 파일 읽기
dcm_file = "/home/ubuntu/upload/251105_Final_00001.dcm"

try:
    ds = pydicom.dcmread(dcm_file)
    
    print("=" * 80)
    print("11월 최종 DICOM 파일 기본 정보")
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
        expected_size = ds.Rows * ds.Columns * (ds.BitsAllocated // 8)
        print(f"예상 Pixel Data 크기: {expected_size} bytes")
    
    print("\n" + "=" * 80)
    print("전체 DICOM 태그 목록")
    print("=" * 80)
    
    # 모든 태그를 딕셔너리로 저장
    all_tags = []
    for elem in ds:
        tag_str = f"({elem.tag.group:04X},{elem.tag.element:04X})"
        try:
            value_str = str(elem.value)
            if len(value_str) > 100:
                value_str = value_str[:100] + "..."
        except:
            value_str = "<binary data>"
        
        all_tags.append({
            'tag': tag_str,
            'name': elem.name,
            'vr': elem.VR,
            'value': value_str
        })
        
        print(f"{tag_str:20} {elem.VR:4} {elem.name:40} = {value_str}")
    
    print(f"\n총 {len(all_tags)}개의 태그")
    
    print("\n" + "=" * 80)
    print("파일 메타 정보")
    print("=" * 80)
    if hasattr(ds, 'file_meta'):
        for elem in ds.file_meta:
            tag_str = f"({elem.tag.group:04X},{elem.tag.element:04X})"
            print(f"{tag_str:20} {elem.VR:4} {elem.name:40} = {elem.value}")
    
    # XML 생성을 위한 정보 출력
    print("\n" + "=" * 80)
    print("XML 생성을 위한 태그 정보 (PixelData 제외)")
    print("=" * 80)
    
    xml_output = []
    xml_output.append("<DicomMetadata>")
    
    for elem in ds:
        # PixelData는 제외
        if elem.tag == (0x7FE0, 0x0010):
            continue
            
        tag_str = f"({elem.tag.group:04X},{elem.tag.element:04X})"
        
        try:
            value_str = str(elem.value)
            # 리스트나 멀티밸류는 백슬래시로 구분
            if hasattr(elem.value, '__iter__') and not isinstance(elem.value, (str, bytes)):
                value_str = '\\'.join(str(v) for v in elem.value)
        except:
            value_str = ""
        
        xml_output.append(f"  <DicomTag>")
        xml_output.append(f"    <Tag>{tag_str}</Tag><!-- {elem.name} -->")
        xml_output.append(f"    <Value>{value_str}</Value>")
        xml_output.append(f"  </DicomTag>")
    
    xml_output.append("</DicomMetadata>")
    
    # XML 파일로 저장
    with open('/home/ubuntu/november_extracted.xml', 'w', encoding='utf-8') as f:
        f.write('\n'.join(xml_output))
    
    print("XML 구조가 '/home/ubuntu/november_extracted.xml'에 저장되었습니다.")
    
except Exception as e:
    print(f"오류 발생: {e}")
    import traceback
    traceback.print_exc()
