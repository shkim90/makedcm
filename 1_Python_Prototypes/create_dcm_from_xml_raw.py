#!/usr/bin/env python3
"""
XML과 RAW 파일로부터 DICOM 파일을 생성하는 스크립트

사용법:
    python3 create_dcm_from_xml_raw.py <xml_file> <raw_file> <output_dcm>
    
예시:
    python3 create_dcm_from_xml_raw.py 250808_DICONDE.xml 250808_DICONDE.raw output.dcm
"""

import pydicom
from pydicom.dataset import Dataset, FileDataset, FileMetaDataset
from pydicom.uid import ExplicitVRLittleEndian
import xml.etree.ElementTree as ET
import datetime
import sys
import os

def parse_xml_tags(xml_file):
    """XML 파일에서 DICOM 태그를 파싱"""
    tree = ET.parse(xml_file)
    root = tree.getroot()
    
    tags = {}
    for dicom_tag in root.findall('DicomTag'):
        tag_elem = dicom_tag.find('Tag')
        value_elem = dicom_tag.find('Value')
        
        if tag_elem is not None and value_elem is not None:
            tag_str = tag_elem.text.strip()
            value_str = value_elem.text.strip()
            
            # 태그 형식: (0008,0016) -> 0x00080016
            tag_str = tag_str.replace('(', '').replace(')', '').replace(',', '')
            tag_hex = int(tag_str, 16)
            
            tags[tag_hex] = value_str
    
    return tags

def get_tag_value(tags, group, element, default=None):
    """특정 태그 값을 가져오기"""
    tag_hex = (group << 16) | element
    return tags.get(tag_hex, default)

def create_dicom_from_xml_raw(xml_file, raw_file, output_file):
    """XML과 RAW 파일로부터 DICOM 파일 생성"""
    
    # XML 파싱
    print(f"XML 파일 파싱 중: {xml_file}")
    tags = parse_xml_tags(xml_file)
    print(f"  -> {len(tags)}개의 DICOM 태그 발견")
    
    # RAW 파일 읽기
    print(f"\nRAW 파일 읽기 중: {raw_file}")
    with open(raw_file, 'rb') as f:
        pixel_data = f.read()
    print(f"  -> {len(pixel_data)} bytes 읽음")
    
    # 이미지 크기 정보 추출
    rows = int(get_tag_value(tags, 0x0028, 0x0010, "0"))
    columns = int(get_tag_value(tags, 0x0028, 0x0011, "0"))
    bits_allocated = int(get_tag_value(tags, 0x0028, 0x0100, "16"))
    
    print(f"\n이미지 정보:")
    print(f"  - 크기: {rows} x {columns}")
    print(f"  - Bits Allocated: {bits_allocated}")
    print(f"  - 예상 픽셀 데이터 크기: {rows * columns * (bits_allocated // 8)} bytes")
    
    # File Meta Information 생성
    file_meta = FileMetaDataset()
    file_meta.MediaStorageSOPClassUID = get_tag_value(tags, 0x0008, 0x0016, "1.2.840.10008.5.1.4.1.1.1.1")
    file_meta.MediaStorageSOPInstanceUID = get_tag_value(tags, 0x0008, 0x0018, pydicom.uid.generate_uid())
    file_meta.TransferSyntaxUID = ExplicitVRLittleEndian
    file_meta.ImplementationClassUID = pydicom.uid.generate_uid()
    
    # Dataset 생성
    ds = FileDataset(output_file, {}, file_meta=file_meta, preamble=b"\0" * 128)
    
    # 필수 태그 설정
    ds.is_little_endian = True
    ds.is_implicit_VR = False
    
    # XML에서 읽은 태그들을 Dataset에 추가
    print(f"\nDICOM Dataset 생성 중...")
    
    # Image Type
    image_type_str = get_tag_value(tags, 0x0008, 0x0008, "ORIGINAL\\PRIMARY")
    ds.ImageType = image_type_str.split('\\')
    
    # SOP Class UID & Instance UID
    ds.SOPClassUID = file_meta.MediaStorageSOPClassUID
    ds.SOPInstanceUID = file_meta.MediaStorageSOPInstanceUID
    
    # Acquisition Date & Time
    ds.AcquisitionDate = get_tag_value(tags, 0x0008, 0x0022, "")
    ds.AcquisitionTime = get_tag_value(tags, 0x0008, 0x0032, "")
    
    # Manufacturer Information
    ds.Manufacturer = get_tag_value(tags, 0x0008, 0x0070, "")
    ds.OperatorsName = get_tag_value(tags, 0x0008, 0x1070, "")
    ds.ManufacturerModelName = get_tag_value(tags, 0x0008, 0x1090, "")
    
    # Patient Information
    ds.PatientName = get_tag_value(tags, 0x0010, 0x0010, "")
    ds.PatientID = get_tag_value(tags, 0x0010, 0x0020, "")
    
    # Equipment Information
    ds.KVP = get_tag_value(tags, 0x0018, 0x0060, "")
    ds.DeviceSerialNumber = get_tag_value(tags, 0x0018, 0x1000, "")
    ds.ExposureTime = get_tag_value(tags, 0x0018, 0x1150, "")
    ds.Exposure = get_tag_value(tags, 0x0018, 0x1152, "")
    
    # Imager Pixel Spacing
    imager_pixel_spacing = get_tag_value(tags, 0x0018, 0x1164, "0.1")
    ds.ImagerPixelSpacing = [float(imager_pixel_spacing), float(imager_pixel_spacing)]
    
    ds.DetectorType = get_tag_value(tags, 0x0018, 0x7004, "")
    
    # Study & Series Information
    ds.StudyInstanceUID = get_tag_value(tags, 0x0020, 0x000D, pydicom.uid.generate_uid())
    ds.SeriesInstanceUID = get_tag_value(tags, 0x0020, 0x000E, pydicom.uid.generate_uid())
    ds.StudyID = get_tag_value(tags, 0x0020, 0x0010, "")
    
    # Image Information
    ds.SamplesPerPixel = 1
    ds.PhotometricInterpretation = get_tag_value(tags, 0x0028, 0x0004, "MONOCHROME2")
    ds.NumberOfFrames = 1
    ds.Rows = rows
    ds.Columns = columns
    
    # Pixel Spacing
    pixel_spacing = get_tag_value(tags, 0x0028, 0x0030, "0.035")
    ds.PixelSpacing = [float(pixel_spacing), float(pixel_spacing)]
    
    ds.BitsAllocated = bits_allocated
    ds.BitsStored = int(get_tag_value(tags, 0x0028, 0x0101, str(bits_allocated)))
    ds.HighBit = ds.BitsStored - 1
    ds.PixelRepresentation = int(get_tag_value(tags, 0x0028, 0x0103, "0"))
    
    # Pixel Spacing Calibration Description
    pixel_spacing_calib = get_tag_value(tags, 0x0028, 0x0A04, "")
    if pixel_spacing_calib:
        ds.PixelSpacingCalibrationDescription = pixel_spacing_calib
    
    # Source Information (RT 관련 태그)
    source_type = get_tag_value(tags, 0x300A, 0x0214, "")
    if source_type:
        ds.add_new((0x300A, 0x0214), 'CS', source_type)
    
    source_isotope = get_tag_value(tags, 0x300A, 0x0226, "")
    if source_isotope:
        ds.add_new((0x300A, 0x0226), 'LO', source_isotope)
    
    # Pixel Data 추가
    ds.PixelData = pixel_data
    
    # DICOM 파일 저장
    print(f"\nDICOM 파일 저장 중: {output_file}")
    ds.save_as(output_file, write_like_original=False)
    print(f"  -> 저장 완료!")
    
    return ds

def main():
    if len(sys.argv) != 4:
        print("사용법: python3 create_dcm_from_xml_raw.py <xml_file> <raw_file> <output_dcm>")
        print("예시: python3 create_dcm_from_xml_raw.py 250808_DICONDE.xml 250808_DICONDE.raw output.dcm")
        sys.exit(1)
    
    xml_file = sys.argv[1]
    raw_file = sys.argv[2]
    output_file = sys.argv[3]
    
    # 파일 존재 확인
    if not os.path.exists(xml_file):
        print(f"오류: XML 파일을 찾을 수 없습니다: {xml_file}")
        sys.exit(1)
    
    if not os.path.exists(raw_file):
        print(f"오류: RAW 파일을 찾을 수 없습니다: {raw_file}")
        sys.exit(1)
    
    print("=" * 80)
    print("XML과 RAW 파일로부터 DICOM 파일 생성")
    print("=" * 80)
    
    try:
        ds = create_dicom_from_xml_raw(xml_file, raw_file, output_file)
        
        print("\n" + "=" * 80)
        print("생성 완료!")
        print("=" * 80)
        print(f"\n생성된 파일: {output_file}")
        print(f"파일 크기: {os.path.getsize(output_file)} bytes")
        
    except Exception as e:
        print(f"\n오류 발생: {e}")
        import traceback
        traceback.print_exc()
        sys.exit(1)

if __name__ == "__main__":
    main()
