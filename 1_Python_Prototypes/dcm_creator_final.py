#!/usr/bin/env python3
"""
Techvalley DCM Creator - Final Version
Pavel 검증 기준 준수 XML to DICOM 변환 스크립트

사용법:
    python3 dcm_creator_final.py <xml_file> <raw_file> <output_dcm>
    
예시:
    python3 dcm_creator_final.py sample.xml sample.raw output.dcm
    
작성: 2026년 2월
기준: Pavel Zaytsev 검증 표준 (180_500_N_8F.xml)
"""

import pydicom
from pydicom.dataset import Dataset, FileDataset, FileMetaDataset
from pydicom.uid import ExplicitVRLittleEndian
import xml.etree.ElementTree as ET
import datetime
import sys
import os
import re

class DCMCreator:
    """DICOM 파일 생성 클래스"""
    
    def __init__(self):
        self.validation_errors = []
        self.validation_warnings = []
    
    def parse_xml_tags(self, xml_file):
        """XML 파일에서 DICOM 태그를 파싱"""
        print(f"[1/5] XML 파일 파싱 중: {xml_file}")
        
        try:
            tree = ET.parse(xml_file)
            root = tree.getroot()
        except ET.ParseError as e:
            raise ValueError(f"XML 파싱 오류: {e}")
        
        # 루트 태그 확인
        if root.tag != 'DicomMetadata':
            raise ValueError(f"XML 루트 태그가 'DicomMetadata'가 아닙니다: {root.tag}")
        
        tags = {}
        for dicom_tag in root.findall('DicomTag'):
            tag_elem = dicom_tag.find('Tag')
            value_elem = dicom_tag.find('Value')
            
            if tag_elem is not None and value_elem is not None:
                tag_str = tag_elem.text.strip()
                value_str = value_elem.text.strip() if value_elem.text else ""
                
                # 빈 값, NONE, FALSE 체크
                if not value_str or value_str.upper() in ['NONE', 'FALSE']:
                    continue
                
                # 태그 형식: (0008,0016) -> 0x00080016
                tag_str = tag_str.replace('(', '').replace(')', '').replace(',', '')
                try:
                    tag_hex = int(tag_str, 16)
                    tags[tag_hex] = value_str
                except ValueError:
                    self.validation_warnings.append(f"잘못된 태그 형식 무시: {tag_str}")
        
        print(f"  -> {len(tags)}개의 유효한 DICOM 태그 발견")
        return tags
    
    def validate_tags(self, tags):
        """Pavel 검증 기준에 따른 태그 검증"""
        print(f"[2/5] Pavel 검증 기준에 따른 태그 검증 중...")
        
        # 1. Series Instance UID에 .S 체크
        series_uid = self.get_tag_value(tags, 0x0020, 0x000E)
        if series_uid and series_uid.endswith('.S'):
            self.validation_errors.append("Series Instance UID에 '.S'가 포함되어 있습니다")
        
        # 2. Detector Type 대문자 체크
        detector_type = self.get_tag_value(tags, 0x0018, 0x7004)
        if detector_type and detector_type != detector_type.upper():
            self.validation_errors.append(f"Detector Type은 대문자여야 합니다: {detector_type}")
        
        # 3. Acquisition Date 형식 체크 (YYYYMMDD)
        acq_date = self.get_tag_value(tags, 0x0008, 0x0022)
        if acq_date and not re.match(r'^\d{8}$', acq_date):
            self.validation_errors.append(f"Acquisition Date 형식 오류 (YYYYMMDD 필요): {acq_date}")
        
        # 4. Image Type 형식 체크 (ORIGINAL\PRIMARY 또는 DERIVED\SECONDARY)
        image_type = self.get_tag_value(tags, 0x0008, 0x0008)
        if image_type:
            if '\\' not in image_type and '/' not in image_type:
                self.validation_errors.append(f"Image Type은 두 요소를 포함해야 합니다: {image_type}")
        
        # 5. Photometric Interpretation 철자 체크
        photometric = self.get_tag_value(tags, 0x0028, 0x0004)
        if photometric and 'MONOCROME' in photometric:
            self.validation_errors.append(f"Photometric Interpretation 철자 오류: {photometric} (MONOCHROME2 필요)")
        
        # 6. Exposure Current 정수 체크
        exposure = self.get_tag_value(tags, 0x0018, 0x1152)
        if exposure:
            try:
                float_val = float(exposure)
                if float_val != int(float_val):
                    self.validation_warnings.append(f"Exposure Current는 정수여야 합니다: {exposure}")
            except ValueError:
                pass
        
        # 검증 결과 출력
        if self.validation_errors:
            print(f"  ❌ {len(self.validation_errors)}개의 오류 발견:")
            for error in self.validation_errors:
                print(f"     - {error}")
            raise ValueError("XML 검증 실패. 위 오류를 수정하세요.")
        
        if self.validation_warnings:
            print(f"  ⚠️  {len(self.validation_warnings)}개의 경고:")
            for warning in self.validation_warnings:
                print(f"     - {warning}")
        else:
            print(f"  ✅ 모든 검증 통과")
    
    def get_tag_value(self, tags, group, element, default=None):
        """특정 태그 값을 가져오기"""
        tag_hex = (group << 16) | element
        return tags.get(tag_hex, default)
    
    def read_raw_file(self, raw_file):
        """RAW 파일 읽기"""
        print(f"[3/5] RAW 파일 읽기 중: {raw_file}")
        
        if not os.path.exists(raw_file):
            raise FileNotFoundError(f"RAW 파일을 찾을 수 없습니다: {raw_file}")
        
        with open(raw_file, 'rb') as f:
            pixel_data = f.read()
        
        print(f"  -> {len(pixel_data):,} bytes 읽음")
        return pixel_data
    
    def create_dicom_dataset(self, tags, pixel_data, output_file):
        """DICOM Dataset 생성"""
        print(f"[4/5] DICOM Dataset 생성 중...")
        
        # 이미지 크기 정보 추출
        rows = int(self.get_tag_value(tags, 0x0028, 0x0010, "0"))
        columns = int(self.get_tag_value(tags, 0x0028, 0x0011, "0"))
        bits_allocated = int(self.get_tag_value(tags, 0x0028, 0x0100, "16"))
        
        # 픽셀 데이터 크기 검증
        expected_size = rows * columns * (bits_allocated // 8)
        if len(pixel_data) != expected_size:
            raise ValueError(
                f"RAW 파일 크기 불일치: "
                f"예상 {expected_size:,} bytes, 실제 {len(pixel_data):,} bytes"
            )
        
        print(f"  - 이미지 크기: {rows} x {columns}")
        print(f"  - Bits Allocated: {bits_allocated}")
        print(f"  - Pixel Data: {len(pixel_data):,} bytes ✅")
        
        # File Meta Information 생성
        file_meta = FileMetaDataset()
        file_meta.MediaStorageSOPClassUID = self.get_tag_value(
            tags, 0x0008, 0x0016, "1.2.840.10008.5.1.4.1.1.1.1"
        )
        file_meta.MediaStorageSOPInstanceUID = self.get_tag_value(
            tags, 0x0008, 0x0018, pydicom.uid.generate_uid()
        )
        file_meta.TransferSyntaxUID = ExplicitVRLittleEndian
        file_meta.ImplementationClassUID = pydicom.uid.generate_uid()
        
        # Dataset 생성
        ds = FileDataset(output_file, {}, file_meta=file_meta, preamble=b"\0" * 128)
        ds.is_little_endian = True
        ds.is_implicit_VR = False
        
        # Image Type (ORIGINAL\PRIMARY 또는 ORIGINAL/PRIMARY)
        image_type_str = self.get_tag_value(tags, 0x0008, 0x0008, "ORIGINAL\\PRIMARY")
        if '/' in image_type_str:
            image_type_str = image_type_str.replace('/', '\\')
        ds.ImageType = image_type_str.split('\\')
        
        # SOP Class UID & Instance UID
        ds.SOPClassUID = file_meta.MediaStorageSOPClassUID
        ds.SOPInstanceUID = file_meta.MediaStorageSOPInstanceUID
        
        # Acquisition Date & Time
        ds.AcquisitionDate = self.get_tag_value(tags, 0x0008, 0x0022, "")
        ds.AcquisitionTime = self.get_tag_value(tags, 0x0008, 0x0032, "")
        
        # Manufacturer Information
        ds.Manufacturer = self.get_tag_value(tags, 0x0008, 0x0070, "")
        operators_name = self.get_tag_value(tags, 0x0008, 0x1070, "")
        if operators_name:
            ds.OperatorsName = operators_name
        ds.ManufacturerModelName = self.get_tag_value(tags, 0x0008, 0x1090, "")
        
        # Patient Information
        ds.PatientName = self.get_tag_value(tags, 0x0010, 0x0010, "")
        ds.PatientID = self.get_tag_value(tags, 0x0010, 0x0020, "")
        
        # Equipment Information
        kvp_str = self.get_tag_value(tags, 0x0018, 0x0060, "")
        if kvp_str:
            ds.KVP = kvp_str
        
        device_serial = self.get_tag_value(tags, 0x0018, 0x1000, "")
        if device_serial:
            ds.DeviceSerialNumber = device_serial
        
        exp_time_str = self.get_tag_value(tags, 0x0018, 0x1150, "")
        if exp_time_str:
            ds.ExposureTime = exp_time_str
        
        exposure_str = self.get_tag_value(tags, 0x0018, 0x1152, "")
        if exposure_str:
            # 정수로 변환 (Pavel 권장)
            try:
                ds.Exposure = str(int(float(exposure_str)))
            except ValueError:
                ds.Exposure = exposure_str
        
        # Imager Pixel Spacing
        imager_pixel_spacing = self.get_tag_value(tags, 0x0018, 0x1164, "0.1")
        ds.ImagerPixelSpacing = [float(imager_pixel_spacing), float(imager_pixel_spacing)]
        
        detector_type = self.get_tag_value(tags, 0x0018, 0x7004, "")
        if detector_type:
            ds.DetectorType = detector_type
        
        # Study & Series Information
        ds.StudyInstanceUID = self.get_tag_value(tags, 0x0020, 0x000D, pydicom.uid.generate_uid())
        
        series_uid = self.get_tag_value(tags, 0x0020, 0x000E, pydicom.uid.generate_uid())
        # .S 제거 (Pavel 권장)
        if series_uid.endswith('.S'):
            series_uid = series_uid[:-2]
        ds.SeriesInstanceUID = series_uid
        
        study_id = self.get_tag_value(tags, 0x0020, 0x0010, "")
        if study_id:
            ds.StudyID = study_id
        
        # Image Information
        ds.SamplesPerPixel = 1
        ds.PhotometricInterpretation = self.get_tag_value(tags, 0x0028, 0x0004, "MONOCHROME2")
        ds.Rows = rows
        ds.Columns = columns
        
        # Pixel Spacing
        pixel_spacing = self.get_tag_value(tags, 0x0028, 0x0030, "0.035")
        ds.PixelSpacing = [float(pixel_spacing), float(pixel_spacing)]
        
        ds.BitsAllocated = bits_allocated
        
        bits_stored_str = self.get_tag_value(tags, 0x0028, 0x0101, str(bits_allocated))
        ds.BitsStored = int(bits_stored_str)
        ds.HighBit = ds.BitsStored - 1
        
        pixel_rep_str = self.get_tag_value(tags, 0x0028, 0x0103, "0")
        ds.PixelRepresentation = int(pixel_rep_str)
        
        # Pixel Spacing Calibration Description
        pixel_spacing_calib = self.get_tag_value(tags, 0x0028, 0x0A04, "")
        if pixel_spacing_calib:
            ds.PixelSpacingCalibrationDescription = pixel_spacing_calib
        
        # Source Information (RT 관련 태그)
        source_type = self.get_tag_value(tags, 0x300A, 0x0214, "")
        if source_type:
            ds.add_new((0x300A, 0x0214), 'CS', source_type)
        
        source_isotope = self.get_tag_value(tags, 0x300A, 0x0226, "")
        if source_isotope:
            ds.add_new((0x300A, 0x0226), 'LO', source_isotope)
        
        # Pixel Data 추가
        ds.PixelData = pixel_data
        
        return ds
    
    def save_dicom(self, ds, output_file):
        """DICOM 파일 저장"""
        print(f"[5/5] DICOM 파일 저장 중: {output_file}")
        ds.save_as(output_file, write_like_original=False)
        file_size = os.path.getsize(output_file)
        print(f"  -> 저장 완료! ({file_size:,} bytes)")
    
    def create(self, xml_file, raw_file, output_file):
        """XML과 RAW 파일로부터 DICOM 파일 생성"""
        print("=" * 80)
        print("Techvalley DCM Creator - Pavel 검증 기준 준수")
        print("=" * 80)
        
        try:
            # 1. XML 파싱
            tags = self.parse_xml_tags(xml_file)
            
            # 2. 검증
            self.validate_tags(tags)
            
            # 3. RAW 파일 읽기
            pixel_data = self.read_raw_file(raw_file)
            
            # 4. DICOM Dataset 생성
            ds = self.create_dicom_dataset(tags, pixel_data, output_file)
            
            # 5. 저장
            self.save_dicom(ds, output_file)
            
            print("\n" + "=" * 80)
            print("✅ DCM 파일 생성 성공!")
            print("=" * 80)
            print(f"출력 파일: {output_file}")
            print(f"파일 크기: {os.path.getsize(output_file):,} bytes")
            
            return True
            
        except Exception as e:
            print(f"\n❌ 오류 발생: {e}")
            import traceback
            traceback.print_exc()
            return False

def main():
    if len(sys.argv) != 4:
        print("사용법: python3 dcm_creator_final.py <xml_file> <raw_file> <output_dcm>")
        print("예시: python3 dcm_creator_final.py sample.xml sample.raw output.dcm")
        sys.exit(1)
    
    xml_file = sys.argv[1]
    raw_file = sys.argv[2]
    output_file = sys.argv[3]
    
    # 파일 존재 확인
    if not os.path.exists(xml_file):
        print(f"❌ XML 파일을 찾을 수 없습니다: {xml_file}")
        sys.exit(1)
    
    if not os.path.exists(raw_file):
        print(f"❌ RAW 파일을 찾을 수 없습니다: {raw_file}")
        sys.exit(1)
    
    # DCM 생성
    creator = DCMCreator()
    success = creator.create(xml_file, raw_file, output_file)
    
    sys.exit(0 if success else 1)

if __name__ == "__main__":
    main()
