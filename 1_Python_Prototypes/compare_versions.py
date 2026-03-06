#!/usr/bin/env python3
import pydicom

# 8월과 11월 DCM 파일 읽기
august_dcm = "/home/ubuntu/upload/output_250808.dcm"
november_dcm = "/home/ubuntu/upload/251105_Final_00001.dcm"

ds_aug = pydicom.dcmread(august_dcm)
ds_nov = pydicom.dcmread(november_dcm)

print("=" * 80)
print("8월 vs 11월 DICOM 파일 비교 분석")
print("=" * 80)

# 기본 정보 비교
print("\n## 기본 정보 비교")
print(f"{'항목':<40} {'8월 버전':<30} {'11월 버전':<30}")
print("-" * 100)
print(f"{'이미지 크기':<40} {ds_aug.Rows} x {ds_aug.Columns:<20} {ds_nov.Rows} x {ds_nov.Columns:<20}")
print(f"{'Pixel Data 크기':<40} {len(ds_aug.PixelData):,} bytes{'':<10} {len(ds_nov.PixelData):,} bytes")
print(f"{'Patient Name':<40} {str(ds_aug.PatientName):<30} {str(ds_nov.PatientName):<30}")
print(f"{'Patient ID':<40} {str(ds_aug.PatientID):<30} {str(ds_nov.PatientID):<30}")

# 8월 태그 수집
aug_tags = {}
for elem in ds_aug:
    if elem.tag == (0x7FE0, 0x0010):  # PixelData 제외
        continue
    tag_str = f"({elem.tag.group:04X},{elem.tag.element:04X})"
    aug_tags[tag_str] = {
        'name': elem.name,
        'vr': elem.VR,
        'value': str(elem.value)
    }

# 11월 태그 수집
nov_tags = {}
for elem in ds_nov:
    if elem.tag == (0x7FE0, 0x0010):  # PixelData 제외
        continue
    tag_str = f"({elem.tag.group:04X},{elem.tag.element:04X})"
    nov_tags[tag_str] = {
        'name': elem.name,
        'vr': elem.VR,
        'value': str(elem.value)
    }

print(f"\n{'태그 개수':<40} {len(aug_tags)}개{'':<25} {len(nov_tags)}개")

# 새로 추가된 태그
new_tags = set(nov_tags.keys()) - set(aug_tags.keys())
print(f"\n## 11월에 새로 추가된 태그 ({len(new_tags)}개)")
print("-" * 80)
for tag in sorted(new_tags):
    info = nov_tags[tag]
    print(f"{tag:20} {info['vr']:4} {info['name']:40} = {info['value']}")

# 제거된 태그
removed_tags = set(aug_tags.keys()) - set(nov_tags.keys())
print(f"\n## 11월에 제거된 태그 ({len(removed_tags)}개)")
print("-" * 80)
if removed_tags:
    for tag in sorted(removed_tags):
        info = aug_tags[tag]
        print(f"{tag:20} {info['vr']:4} {info['name']:40} = {info['value']}")
else:
    print("없음")

# 값이 변경된 태그
changed_tags = []
for tag in set(aug_tags.keys()) & set(nov_tags.keys()):
    if aug_tags[tag]['value'] != nov_tags[tag]['value']:
        changed_tags.append(tag)

print(f"\n## 값이 변경된 태그 ({len(changed_tags)}개)")
print("-" * 80)
for tag in sorted(changed_tags):
    info = aug_tags[tag]
    print(f"\n{tag} - {info['name']}")
    print(f"  8월:  {aug_tags[tag]['value']}")
    print(f"  11월: {nov_tags[tag]['value']}")

# 동일한 태그
same_tags = []
for tag in set(aug_tags.keys()) & set(nov_tags.keys()):
    if aug_tags[tag]['value'] == nov_tags[tag]['value']:
        same_tags.append(tag)

print(f"\n## 값이 동일한 태그 ({len(same_tags)}개)")
print("-" * 80)
for tag in sorted(same_tags):
    info = aug_tags[tag]
    print(f"{tag:20} {info['name']:40} = {info['value']}")

print("\n" + "=" * 80)
print("요약")
print("=" * 80)
print(f"8월 총 태그 수: {len(aug_tags)}개")
print(f"11월 총 태그 수: {len(nov_tags)}개")
print(f"새로 추가된 태그: {len(new_tags)}개")
print(f"제거된 태그: {len(removed_tags)}개")
print(f"값이 변경된 태그: {len(changed_tags)}개")
print(f"값이 동일한 태그: {len(same_tags)}개")
