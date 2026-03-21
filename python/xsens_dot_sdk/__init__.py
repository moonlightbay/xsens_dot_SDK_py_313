import os
from pathlib import Path


def _configure_windows_dll_search_path() -> None:
    if os.name != "nt" or not hasattr(os, "add_dll_directory"):
        return

    candidates = []

    env_bin = os.environ.get("XSENS_DOT_SDK_BIN", "").strip()
    if env_bin:
        candidates.append(Path(env_bin))

    package_dir = Path(__file__).resolve().parent
    candidates.append(package_dir)
    candidates.append(package_dir / "bin")

    for path in candidates:
        if path.is_dir():
            try:
                os.add_dll_directory(str(path))
            except OSError:
                pass


_configure_windows_dll_search_path()

from ._core import (
    ConnectionManager,
    DeviceState,
    DotDevice,
    DotFirmwareUpdateResult,
    LogOptions,
    PayloadMode,
    PortInfo,
    RecordingAcknowledgeResult,
    RecordingExportDataField,
    RecordingInfo,
    RecordingTimeInfo,
    ResetMethod,
    SyncAcknowledgeResult,
    UsbDevice,
    Version,
    XsDataPacket,
    XsAnalogInData,
    XsCalibratedData,
    XsDeviceId,
    XsDotCallback,
    XsEuler,
    XsFilterProfile,
    XsIntArray,
    XsMatrix,
    XsPressure,
    XsQuaternion,
    XsRange,
    XsTimeStamp,
    XsTimeInfo,
    XsTimeStamp_nowMs,
    XsVector,
    device_state_to_string,
    dot_firmware_update_result_to_string,
    payload_mode_to_string,
    recording_ack_to_string,
    recording_export_field_to_string,
    result_to_string,
    sync_ack_to_string,
    xsdotsdkDllVersion,
)


def _export_enum_aliases(prefix: str, enum_cls, names: list[str]) -> list[str]:
    exported = []
    for name in names:
        alias = f"{prefix}{name}"
        globals()[alias] = getattr(enum_cls, name)
        exported.append(alias)
    return exported


XsVersion = Version
XsDotConnectionManager = ConnectionManager
XsDotDevice = DotDevice
XsDotUsbDevice = UsbDevice
XsPortInfo = PortInfo
XsRecordingInfo = RecordingInfo
XsRecordingTimeInfo = RecordingTimeInfo

XsResultValueToString = result_to_string
XsPayloadModeToString = payload_mode_to_string
XsRecordingAcknowledgeResultToString = recording_ack_to_string
XsSyncAcknowledgeResultToString = sync_ack_to_string
XsDeviceStateToString = device_state_to_string
XsRecordingExportDataFieldToString = recording_export_field_to_string
XsDotFirmwareUpdateResultToString = dot_firmware_update_result_to_string

_result_value_aliases = []
for alias_name, value in [
    ("XRV_OK", 0),
    ("XRV_INVALIDPARAM", 33),
    ("XRV_ERROR", 256),
    ("XRV_TIMEOUT", 258),
    ("XRV_NOTFOUND", 262),
    ("XRV_INVALIDOPERATION", 265),
    ("XRV_BUSY", 276),
    ("XRV_ABORTED", 302),
    ("XRV_UNSUPPORTED", 303),
    ("XRV_MEASUREMENTFAILED", 305),
    ("XRV_STARTRECORDINGFAILED", 306),
    ("XRV_STOPRECORDINGFAILED", 307),
    ("XRV_BLUETOOTH_SCANNING_ERROR", 500),
    ("XRV_FLASH_PROCESS_BUSY", 501),
    ("XRV_FLASH_FULL", 502),
    ("XRV_INVALID_FLASHFORMAT", 503),
    ("XRV_SYNC_TOO_FEW_DEVICES", 504),
    ("XRV_SYNC_COULD_NOT_START", 505),
    ("XRV_SYNC_SETTINGS_MISMATCH", 506),
    ("XRV_SYNC_NO_START_ROOT", 507),
    ("XRV_SYNC_NO_START_SCANNER", 508),
    ("XRV_SYNC_NO_RECONNECT", 509),
    ("XRV_SYNC_FAILED", 510),
    ("XRV_SYNC_ROOT_NOT_FOUND", 511),
]:
    globals()[alias_name] = value
    _result_value_aliases.append(alias_name)

_payload_aliases = _export_enum_aliases(
    "XsPayloadMode_",
    PayloadMode,
    [
        "Undefined",
        "HighFidelitywMag",
        "ExtendedQuaternion",
        "CompleteQuaternion",
        "OrientationEuler",
        "OrientationQuaternion",
        "FreeAcceleration",
        "ExtendedEuler",
        "MFM",
        "CompleteEuler",
        "HighFidelity",
        "DeltaQuantitieswMag",
        "DeltaQuantities",
        "RateQuantitieswMag",
        "RateQuantities",
        "CustomMode1",
        "CustomMode2",
        "CustomMode3",
        "CustomMode4",
        "CustomMode5",
    ],
)

_log_aliases = _export_enum_aliases(
    "XsLogOptions_",
    LogOptions,
    [
        "Quaternion",
        "Euler",
        "QuaternionAndEuler",
        "OrientationMask",
    ],
)

_reset_aliases = []
for alias_name, member_name in [
    ("XRM_StoreAlignmentMatrix", "StoreAlignmentMatrix"),
    ("XRM_Heading", "Heading"),
    ("XRM_Object", "Object"),
    ("XRM_Inclination", "Inclination"),
    ("XRM_Alignment", "Alignment"),
    ("XRM_Global", "Global"),
    ("XRM_DefaultHeading", "DefaultHeading"),
    ("XRM_DefaultInclination", "DefaultInclination"),
    ("XRM_DefaultAlignment", "DefaultAlignment"),
    ("XRM_None", "None"),
]:
    globals()[alias_name] = getattr(ResetMethod, member_name)
    _reset_aliases.append(alias_name)

_device_state_aliases = []
for alias_name, member_name in [
    ("XDS_Initial", "Initial"),
    ("XDS_Config", "Config"),
    ("XDS_Idle", "Idle"),
    ("XDS_Measurement", "Measurement"),
    ("XDS_WaitingForRecordingStart", "WaitingForRecordingStart"),
    ("XDS_Recording", "Recording"),
    ("XDS_FlushingData", "FlushingData"),
    ("XDS_Destructing", "Destructing"),
    ("XDS_Exporting", "Exporting"),
    ("XDS_Synchronizing", "Synchronizing"),
]:
    globals()[alias_name] = getattr(DeviceState, member_name)
    _device_state_aliases.append(alias_name)

_recording_ack_aliases = _export_enum_aliases(
    "XsRecordingAcknowledgeResult_",
    RecordingAcknowledgeResult,
    [
        "Success",
        "InvalidCmd",
        "FlashProcessBusy",
        "IdleState",
        "OnErasing",
        "OnRecording",
        "OnExportFlashInfo",
        "OnExportRecordingFileInfo",
        "OnExportRecordingFileData",
        "Unknown",
    ],
)

_sync_ack_aliases = _export_enum_aliases(
    "XsSyncAcknowledgeResult_",
    SyncAcknowledgeResult,
    [
        "Success",
        "Failed",
        "InvalidCmd",
        "Busy",
        "Started",
        "NoEnoughSample",
        "Reserved",
        "SkewTooLarge",
        "StartingTimingErr",
        "Unstarted",
        "Invalid",
        "Unknown",
    ],
)

_recording_field_aliases = []
for alias_name, member_name in [
    ("RecordingData_Timestamp", "Timestamp"),
    ("RecordingData_Quaternion", "Quaternion"),
    ("RecordingData_iQ", "iQ"),
    ("RecordingData_iV", "iV"),
    ("RecordingData_Euler", "Euler"),
    ("RecordingData_dQ", "dQ"),
    ("RecordingData_dV", "dV"),
    ("RecordingData_Acceleration", "Acceleration"),
    ("RecordingData_AngularVelocity", "AngularVelocity"),
    ("RecordingData_MagneticField", "MagneticField"),
    ("RecordingData_Status", "Status"),
    ("RecordingData_ClipCountAcc", "ClipCountAcc"),
    ("RecordingData_ClipCountGyro", "ClipCountGyro"),
]:
    globals()[alias_name] = getattr(RecordingExportDataField, member_name)
    _recording_field_aliases.append(alias_name)

_firmware_result_aliases = _export_enum_aliases(
    "XsDotFirmwareUpdateResult_",
    DotFirmwareUpdateResult,
    [
        "Success",
        "NoUsb",
        "NoFwFile",
        "IncorrectFwFile",
        "CommunicationFailure",
        "FailedToStart",
        "FailedToEnd",
        "BootloaderFail",
        "ErrorPreamble",
        "ErrorCmd",
        "ErrorOperating",
        "ErrorPacketCrc",
        "ErrorImageCrc",
        "ErrorIndex",
        "ErrorFlash",
        "ErrorDischarging",
        "ErrorRecording",
        "ErrorDownloadNoCurl",
        "ErrorDownloadNoCurlPerform",
        "ErrorDownloadNoCurlGetInfo",
        "ErrorDownloadCurlEmptyContent",
        "ErrorUnknown",
        "NoNewFWAvailable",
        "InitialValue",
    ],
)

__all__ = [
    "ConnectionManager",
    "DeviceState",
    "DotDevice",
    "DotFirmwareUpdateResult",
    "LogOptions",
    "PayloadMode",
    "PortInfo",
    "RecordingAcknowledgeResult",
    "RecordingExportDataField",
    "RecordingInfo",
    "RecordingTimeInfo",
    "ResetMethod",
    "SyncAcknowledgeResult",
    "UsbDevice",
    "Version",
    "XsDataPacket",
    "XsAnalogInData",
    "XsCalibratedData",
    "XsDeviceId",
    "XsDotCallback",
    "XsDotConnectionManager",
    "XsDotDevice",
    "XsDotFirmwareUpdateResultToString",
    "XsDotUsbDevice",
    "XsDeviceStateToString",
    "XsEuler",
    "XsFilterProfile",
    "XsIntArray",
    "XsMatrix",
    "XsPayloadModeToString",
    "XsPortInfo",
    "XsPressure",
    "XsQuaternion",
    "XsRange",
    "XsRecordingAcknowledgeResultToString",
    "XsRecordingExportDataFieldToString",
    "XsRecordingInfo",
    "XsRecordingTimeInfo",
    "XsResultValueToString",
    "XsSyncAcknowledgeResultToString",
    "XsTimeStamp",
    "XsTimeInfo",
    "XsTimeStamp_nowMs",
    "XsVector",
    "XsVersion",
    "device_state_to_string",
    "dot_firmware_update_result_to_string",
    "payload_mode_to_string",
    "recording_ack_to_string",
    "recording_export_field_to_string",
    "result_to_string",
    "sync_ack_to_string",
    "xsdotsdkDllVersion",
]
__all__ += _payload_aliases
__all__ += _log_aliases
__all__ += _reset_aliases
__all__ += _device_state_aliases
__all__ += _recording_ack_aliases
__all__ += _sync_ack_aliases
__all__ += _recording_field_aliases
__all__ += _firmware_result_aliases
__all__ += _result_value_aliases
