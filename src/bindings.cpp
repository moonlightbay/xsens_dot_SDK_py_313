#include <algorithm>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <movelladot_pc_sdk.h>
#include <movelladot_pc_sdk/xsdotfirmwareupdateresult.h>
#include <movelladot_pc_sdk/xsrecordingexportdatafield.h>
#include <xstypes/xsbaud.h>
#include <xstypes/xsintarray.h>
#include <xstypes/xsresultvalue.h>
#include <xstypes/xstimestamp.h>

namespace py = pybind11;

namespace {

std::string xs_to_std(const XsString& value)
{
    return value.c_str() ? std::string(value.c_str()) : std::string();
}

XsString std_to_xs(const std::string& value)
{
    return XsString(value.c_str());
}

const char* device_state_to_cstr(XsDeviceState state)
{
    if (state == XDS_Initial) {
        return "Initial";
    }
    if (state == XDS_Config) {
        return "Config";
    }
    if (state == XDS_Idle) {
        return "Idle";
    }
    if (state == XDS_Measurement) {
        return "Measurement";
    }
    if (state == XDS_WaitingForRecordingStart) {
        return "WaitingForRecordingStart";
    }
    if (state == XDS_Recording) {
        return "Recording";
    }
    if (state == XDS_FlushingData) {
        return "FlushingData";
    }
    if (state == XDS_Destructing) {
        return "Destructing";
    }
    if (state == XDS_Exporting) {
        return "Exporting";
    }
    if (state == XDS_Synchronizing) {
        return "Synchronizing";
    }
    return "Unknown";
}

class ConnectionManagerHolder {
public:
    ConnectionManagerHolder()
    {
        manager_ = XsDotConnectionManager::construct();
        if (!manager_) {
            throw std::runtime_error("Failed to create XsDotConnectionManager");
        }
    }

    ~ConnectionManagerHolder()
    {
        if (manager_) {
            manager_->close();
            manager_->destruct();
            manager_ = nullptr;
        }
    }

    XsDotConnectionManager* get() const
    {
        return manager_;
    }

private:
    XsDotConnectionManager* manager_{nullptr};
};

class DeviceId {
public:
    DeviceId() = default;

    explicit DeviceId(const XsDeviceId& value)
        : value_(value)
    {
    }

    explicit DeviceId(const std::string& value)
    {
        value_.fromString(std_to_xs(value));
    }

    const XsDeviceId& native() const
    {
        return value_;
    }

    std::string to_xs_string() const
    {
        return xs_to_std(value_.toString());
    }

    std::string to_string() const
    {
        return to_xs_string();
    }

    void from_string(const std::string& value)
    {
        value_.fromString(std_to_xs(value));
    }

private:
    XsDeviceId value_{};
};

class PortInfo {
public:
    PortInfo() = default;

    explicit PortInfo(const XsPortInfo& info)
        : info_(info)
    {
    }

    XsPortInfo& native()
    {
        return info_;
    }

    const XsPortInfo& native() const
    {
        return info_;
    }

private:
    XsPortInfo info_{};
};

class Euler {
public:
    Euler() = default;

    explicit Euler(const XsEuler& value)
        : value_(value)
    {
    }

    const XsEuler& native() const
    {
        return value_;
    }

private:
    XsEuler value_{};
};

class Vector {
public:
    Vector() = default;

    explicit Vector(const XsVector& value)
        : value_(value)
    {
    }

    const XsVector& native() const
    {
        return value_;
    }

    size_t size() const
    {
        return static_cast<size_t>(value_.size());
    }

    bool empty() const
    {
        return value_.empty();
    }

    double at(size_t index) const
    {
        if (index >= size()) {
            throw std::out_of_range("XsVector index out of range");
        }
        return value_.value(static_cast<XsSize>(index));
    }

private:
    XsVector value_{};
};

class Quaternion {
public:
    Quaternion() = default;

    explicit Quaternion(const XsQuaternion& value)
        : value_(value)
    {
    }

    const XsQuaternion& native() const
    {
        return value_;
    }

private:
    XsQuaternion value_{};
};

class Matrix {
public:
    Matrix() = default;

    explicit Matrix(const XsMatrix& value)
        : value_(value)
    {
    }

    const XsMatrix& native() const
    {
        return value_;
    }

private:
    XsMatrix value_{};
};

class CalibratedData {
public:
    CalibratedData() = default;

    explicit CalibratedData(const XsCalibratedData& value)
        : value_(value)
    {
    }

    const XsCalibratedData& native() const
    {
        return value_;
    }

private:
    XsCalibratedData value_{};
};

class Pressure {
public:
    Pressure() = default;

    explicit Pressure(const XsPressure& value)
        : value_(value)
    {
    }

    const XsPressure& native() const
    {
        return value_;
    }

private:
    XsPressure value_{};
};

class AnalogInData {
public:
    AnalogInData() = default;

    explicit AnalogInData(const XsAnalogInData& value)
        : value_(value)
    {
    }

    const XsAnalogInData& native() const
    {
        return value_;
    }

private:
    XsAnalogInData value_{};
};

class Range {
public:
    Range() = default;

    explicit Range(const XsRange& value)
        : value_(value)
    {
    }

    const XsRange& native() const
    {
        return value_;
    }

private:
    XsRange value_{};
};

class TimeInfo {
public:
    TimeInfo() = default;

    explicit TimeInfo(const XsTimeInfo& value)
        : value_(value)
    {
    }

    const XsTimeInfo& native() const
    {
        return value_;
    }

private:
    XsTimeInfo value_{};
};

class FilterProfile {
public:
    FilterProfile() = default;

    explicit FilterProfile(const XsFilterProfile& value)
        : value_(value)
    {
    }

    const XsFilterProfile& native() const
    {
        return value_;
    }

private:
    XsFilterProfile value_{};
};

class RecordingTimeInfo {
public:
    RecordingTimeInfo() = default;

    explicit RecordingTimeInfo(const XsRecordingTimeInfo& info)
        : info_(info)
    {
    }

    const XsRecordingTimeInfo& native() const
    {
        return info_;
    }

private:
    XsRecordingTimeInfo info_{};
};

class RecordingInfo {
public:
    RecordingInfo() = default;

    explicit RecordingInfo(const XsRecordingInfo& info)
        : info_(info)
    {
    }

    const XsRecordingInfo& native() const
    {
        return info_;
    }

private:
    XsRecordingInfo info_{};
};

class DataPacket {
public:
    DataPacket() = default;

    explicit DataPacket(const XsDataPacket& packet)
        : packet_(packet)
    {
    }

    const XsDataPacket& native() const
    {
        return packet_;
    }

private:
    XsDataPacket packet_{};
};

class IntArray {
public:
    IntArray() = default;

    explicit IntArray(const XsIntArray& values)
        : values_(values)
    {
    }

    const XsIntArray& native() const
    {
        return values_;
    }

    void push_back(int value)
    {
        values_.push_back(value);
    }

    size_t size() const
    {
        return static_cast<size_t>(values_.size());
    }

    int at(size_t index) const
    {
        return values_.at(static_cast<XsSize>(index));
    }

private:
    XsIntArray values_{};
};

class PyXsDotCallback;

class DotDevice {
public:
    DotDevice() = default;

    DotDevice(std::shared_ptr<ConnectionManagerHolder> owner, XsDotDevice* device)
        : owner_(std::move(owner))
        , device_(device)
    {
    }

    bool valid() const
    {
        return device_ != nullptr;
    }

    XsVersion firmwareVersion() const
    {
        ensure_valid();
        return device_->firmwareVersion();
    }

    XsVersion hardwareVersion() const
    {
        ensure_valid();
        return device_->hardwareVersion();
    }

    std::string firmware_version() const
    {
        return xs_to_std(firmwareVersion().toString());
    }

    std::string hardware_version() const
    {
        return xs_to_std(hardwareVersion().toString());
    }

    std::string buildInfo() const
    {
        ensure_valid();
        return xs_to_std(device_->buildInfo());
    }

    std::string build_info() const
    {
        return buildInfo();
    }

    std::string bluetoothAddress() const
    {
        ensure_valid();
        return xs_to_std(device_->bluetoothAddress());
    }

    std::string bluetooth_address() const
    {
        return bluetoothAddress();
    }

    std::string productCode() const
    {
        ensure_valid();
        return xs_to_std(device_->productCode());
    }

    std::string product_code() const
    {
        return productCode();
    }

    std::uint32_t softDeviceVersion() const
    {
        ensure_valid();
        return device_->softDeviceVersion();
    }

    std::uint32_t soft_device_version() const
    {
        return softDeviceVersion();
    }

    std::string deviceTagName() const
    {
        ensure_valid();
        return xs_to_std(device_->deviceTagName());
    }

    std::string tag_name() const
    {
        return deviceTagName();
    }

    bool setDeviceTagName(const std::string& tag_name) const
    {
        ensure_valid();
        return device_->setDeviceTagName(std_to_xs(tag_name));
    }

    bool set_tag_name(const std::string& tag_name) const
    {
        return setDeviceTagName(tag_name);
    }

    std::uint16_t outputRate() const
    {
        ensure_valid();
        return device_->outputRate();
    }

    std::uint16_t output_rate() const
    {
        return outputRate();
    }

    bool setOutputRate(std::uint16_t rate) const
    {
        ensure_valid();
        return device_->setOutputRate(rate);
    }

    bool set_output_rate(std::uint16_t rate) const
    {
        return setOutputRate(rate);
    }

    bool identify() const
    {
        ensure_valid();
        return device_->identify();
    }

    bool powerOff() const
    {
        ensure_valid();
        return device_->powerOff();
    }

    bool power_off() const
    {
        return powerOff();
    }

    bool setPowerOnByUsb(bool enable)
    {
        ensure_valid();
        return device_->setPowerOnByUsb(enable);
    }

    bool set_power_on_by_usb(bool enable)
    {
        return setPowerOnByUsb(enable);
    }

    bool setPowerSavingOptions(int advertisement_timeout, int connected_timeout) const
    {
        ensure_valid();
        return device_->setPowerSavingOptions(advertisement_timeout, connected_timeout);
    }

    bool set_power_saving_options(int advertisement_timeout, int connected_timeout) const
    {
        return setPowerSavingOptions(advertisement_timeout, connected_timeout);
    }

    int getAdvertisementPowerSavingTimeout() const
    {
        ensure_valid();
        return device_->getAdvertisementPowerSavingTimeout();
    }

    int advertisement_power_saving_timeout() const
    {
        return getAdvertisementPowerSavingTimeout();
    }

    int getConnectedPowerSavingTimeout() const
    {
        ensure_valid();
        return device_->getConnectedPowerSavingTimeout();
    }

    int connected_power_saving_timeout() const
    {
        return getConnectedPowerSavingTimeout();
    }

    bool isCharging() const
    {
        ensure_valid();
        return device_->isCharging();
    }

    bool is_charging() const
    {
        return isCharging();
    }

    int batteryLevel() const
    {
        ensure_valid();
        return device_->batteryLevel();
    }

    int battery_level() const
    {
        return batteryLevel();
    }

    FilterProfile onboardFilterProfile() const
    {
        ensure_valid();
        return FilterProfile(device_->onboardFilterProfile());
    }

    bool setOnboardFilterProfile(const std::string& profile_type) const
    {
        ensure_valid();
        return device_->setOnboardFilterProfile(std_to_xs(profile_type));
    }

    std::vector<FilterProfile> getAvailableFilterProfiles() const
    {
        ensure_valid();
        XsFilterProfileArray profiles = device_->getAvailableFilterProfiles();
        std::vector<FilterProfile> out;
        out.reserve(static_cast<size_t>(profiles.size()));
        for (XsSize i = 0; i < profiles.size(); ++i) {
            out.emplace_back(profiles.at(i));
        }
        return out;
    }

    XsPayloadMode payloadMode() const
    {
        ensure_valid();
        return device_->payloadMode();
    }

    XsPayloadMode payload_mode() const
    {
        return payloadMode();
    }

    bool startMeasurement(XsPayloadMode mode) const
    {
        ensure_valid();
        return device_->startMeasurement(mode);
    }

    bool start_measurement(XsPayloadMode mode) const
    {
        return startMeasurement(mode);
    }

    bool stopMeasurement() const
    {
        ensure_valid();
        return device_->stopMeasurement();
    }

    bool stop_measurement() const
    {
        return stopMeasurement();
    }

    XsRecordingAcknowledgeResult getRecordingAckResult() const
    {
        ensure_valid();
        return device_->getRecordingAckResult();
    }

    XsRecordingAcknowledgeResult recording_ack_result() const
    {
        return getRecordingAckResult();
    }

    bool startRecording() const
    {
        ensure_valid();
        return device_->startRecording();
    }

    bool start_recording() const
    {
        return startRecording();
    }

    bool startTimedRecording(int seconds) const
    {
        ensure_valid();
        return device_->startTimedRecording(seconds);
    }

    bool start_timed_recording(int seconds) const
    {
        return startTimedRecording(seconds);
    }

    bool stopRecording() const
    {
        ensure_valid();
        return device_->stopRecording();
    }

    bool stop_recording() const
    {
        return stopRecording();
    }

    bool eraseFlash() const
    {
        ensure_valid();
        return device_->eraseFlash();
    }

    bool erase_flash() const
    {
        return eraseFlash();
    }

    RecordingTimeInfo getRecordingTime() const
    {
        ensure_valid();
        return RecordingTimeInfo(device_->getRecordingTime());
    }

    RecordingTimeInfo recording_time() const
    {
        return getRecordingTime();
    }

    int recordingCount() const
    {
        ensure_valid();
        return device_->recordingCount();
    }

    int recording_count() const
    {
        return recordingCount();
    }

    int usedFlashSizeTotal() const
    {
        ensure_valid();
        return device_->usedFlashSizeTotal();
    }

    int used_flash_size_total() const
    {
        return usedFlashSizeTotal();
    }

    RecordingInfo getRecordingInfo(int index) const
    {
        ensure_valid();
        return RecordingInfo(device_->getRecordingInfo(index));
    }

    RecordingInfo get_recording_info(int index) const
    {
        return getRecordingInfo(index);
    }

    bool selectExportData(const std::vector<int>& fields) const
    {
        ensure_valid();
        XsIntArray array(static_cast<XsSize>(fields.size()), fields.data());
        return device_->selectExportData(array);
    }

    bool selectExportData(const IntArray& fields) const
    {
        ensure_valid();
        return device_->selectExportData(fields.native());
    }

    bool select_export_data(const std::vector<int>& fields) const
    {
        return selectExportData(fields);
    }

    bool startExportRecording(int index) const
    {
        ensure_valid();
        return device_->startExportRecording(index);
    }

    bool start_export_recording(int index) const
    {
        return startExportRecording(index);
    }

    bool stopExportRecording() const
    {
        ensure_valid();
        return device_->stopExportRecording();
    }

    bool stop_export_recording() const
    {
        return stopExportRecording();
    }

    bool startSync(const std::string& root_node_mac) const
    {
        ensure_valid();
        return device_->startSync(std_to_xs(root_node_mac));
    }

    bool start_sync(const std::string& root_node_mac) const
    {
        return startSync(root_node_mac);
    }

    bool stopSync() const
    {
        ensure_valid();
        return device_->stopSync();
    }

    bool stop_sync() const
    {
        return stopSync();
    }

    XsSyncAcknowledgeResult getSyncStatus() const
    {
        ensure_valid();
        return device_->getSyncStatus();
    }

    XsSyncAcknowledgeResult sync_status() const
    {
        return getSyncStatus();
    }

    XsSyncAcknowledgeResult getSyncResult() const
    {
        ensure_valid();
        return device_->getSyncResult();
    }

    XsSyncAcknowledgeResult sync_result() const
    {
        return getSyncResult();
    }

    bool resetOrientation(XsResetMethod method) const
    {
        ensure_valid();
        return device_->resetOrientation(method);
    }

    bool reset_orientation(XsResetMethod method) const
    {
        return resetOrientation(method);
    }

    XsVersion checkForFirmwareUpdate() const
    {
        ensure_valid();
        return device_->checkForFirmwareUpdate();
    }

    std::string check_for_firmware_update() const
    {
        return xs_to_std(checkForFirmwareUpdate().toString());
    }

    XsVersion checkForFirmwareRollback() const
    {
        ensure_valid();
        return device_->checkForFirmwareRollback();
    }

    std::string check_for_firmware_rollback() const
    {
        return xs_to_std(checkForFirmwareRollback().toString());
    }

    XsVersion startFirmwareUpdateFromServer() const
    {
        ensure_valid();
        return device_->startFirmwareUpdateFromServer();
    }

    std::string start_firmware_update_from_server() const
    {
        return xs_to_std(startFirmwareUpdateFromServer().toString());
    }

    XsVersion startFirmwareRollbackFromServer() const
    {
        ensure_valid();
        return device_->startFirmwareRollbackFromServer();
    }

    std::string start_firmware_rollback_from_server() const
    {
        return xs_to_std(startFirmwareRollbackFromServer().toString());
    }

    void startFirmwareUpdateFromFile(const std::string& firmware_file) const
    {
        ensure_valid();
        device_->startFirmwareUpdateFromFile(std_to_xs(firmware_file));
    }

    void start_firmware_update_from_file(const std::string& firmware_file) const
    {
        startFirmwareUpdateFromFile(firmware_file);
    }

    bool startMagneticFieldMapping() const
    {
        ensure_valid();
        return device_->startMagneticFieldMapping();
    }

    bool stopMagneticFieldMapping() const
    {
        ensure_valid();
        return device_->stopMagneticFieldMapping();
    }

    bool gotoConfig() const
    {
        ensure_valid();
        return device_->gotoConfig();
    }

    bool goto_config() const
    {
        return gotoConfig();
    }

    bool enableLogging(const std::string& filename) const
    {
        ensure_valid();
        return device_->enableLogging(std_to_xs(filename));
    }

    bool enable_logging(const std::string& filename) const
    {
        return enableLogging(filename);
    }

    bool disableLogging() const
    {
        ensure_valid();
        return device_->disableLogging();
    }

    bool disable_logging() const
    {
        return disableLogging();
    }

    void setLogOptions(XsLogOptions options) const
    {
        ensure_valid();
        device_->setLogOptions(options);
    }

    void set_log_options(XsLogOptions options) const
    {
        setLogOptions(options);
    }

    void writeDeviceSettingsToFile() const
    {
        ensure_valid();
        device_->writeDeviceSettingsToFile();
    }

    void write_device_settings_to_file() const
    {
        writeDeviceSettingsToFile();
    }

    void writeDeviceSettingsToFile(XsPayloadMode mode) const
    {
        ensure_valid();
        device_->writeDeviceSettingsToFile(mode);
    }

    void write_device_settings_to_file_mode(XsPayloadMode mode) const
    {
        writeDeviceSettingsToFile(mode);
    }

    std::string portName() const
    {
        ensure_valid();
        return xs_to_std(device_->portName());
    }

    std::string port_name() const
    {
        return portName();
    }

    PortInfo portInfo() const
    {
        ensure_valid();
        return PortInfo(device_->portInfo());
    }

    PortInfo port_info() const
    {
        return portInfo();
    }

    DeviceId deviceId() const
    {
        ensure_valid();
        return DeviceId(device_->deviceId());
    }

    std::string device_id() const
    {
        return deviceId().to_xs_string();
    }

    XsDeviceState deviceState() const
    {
        ensure_valid();
        return device_->deviceState();
    }

    int device_state() const
    {
        return static_cast<int>(deviceState());
    }

    XsResultValue lastResult() const
    {
        ensure_valid();
        return device_->lastResult();
    }

    int last_result() const
    {
        return static_cast<int>(lastResult());
    }

    std::string lastResultText() const
    {
        ensure_valid();
        return xs_to_std(device_->lastResultText());
    }

    std::string last_result_text() const
    {
        return lastResultText();
    }

private:
    void ensure_valid() const
    {
        if (!device_) {
            throw std::runtime_error("Invalid XsDotDevice handle");
        }
    }

    std::shared_ptr<ConnectionManagerHolder> owner_;
    XsDotDevice* device_{nullptr};
};

class UsbDevice {
public:
    UsbDevice() = default;

    UsbDevice(std::shared_ptr<ConnectionManagerHolder> owner, XsDotUsbDevice* device)
        : owner_(std::move(owner))
        , device_(device)
    {
    }

    bool valid() const
    {
        return device_ != nullptr;
    }

    std::string productCode() const
    {
        ensure_valid();
        return xs_to_std(device_->productCode());
    }

    std::string bluetoothAddress() const
    {
        ensure_valid();
        return xs_to_std(device_->bluetoothAddress());
    }

    std::string deviceTagName() const
    {
        ensure_valid();
        return xs_to_std(device_->deviceTagName());
    }

    std::uint32_t serialNumber() const
    {
        ensure_valid();
        return device_->serialNumber();
    }

    bool eraseFlash() const
    {
        ensure_valid();
        return device_->eraseFlash();
    }

    int recordingCount() const
    {
        ensure_valid();
        return device_->recordingCount();
    }

    int usedFlashSizeTotal() const
    {
        ensure_valid();
        return device_->usedFlashSizeTotal();
    }

    RecordingInfo getRecordingInfo(int index) const
    {
        ensure_valid();
        return RecordingInfo(device_->getRecordingInfo(index));
    }

    bool selectExportData(const std::vector<int>& fields) const
    {
        ensure_valid();
        XsIntArray array(static_cast<XsSize>(fields.size()), fields.data());
        return device_->selectExportData(array);
    }

    bool selectExportData(const IntArray& fields) const
    {
        ensure_valid();
        return device_->selectExportData(fields.native());
    }

    bool startExportRecording(int index) const
    {
        ensure_valid();
        return device_->startExportRecording(index);
    }

    bool stopExportRecording() const
    {
        ensure_valid();
        return device_->stopExportRecording();
    }

    bool enableLogging(const std::string& filename) const
    {
        ensure_valid();
        return device_->enableLogging(std_to_xs(filename));
    }

    bool disableLogging() const
    {
        ensure_valid();
        return device_->disableLogging();
    }

    void setLogOptions(XsLogOptions options) const
    {
        ensure_valid();
        device_->setLogOptions(options);
    }

    std::string portName() const
    {
        ensure_valid();
        return xs_to_std(device_->portName());
    }

    PortInfo portInfo() const
    {
        ensure_valid();
        return PortInfo(device_->portInfo());
    }

    DeviceId deviceId() const
    {
        ensure_valid();
        return DeviceId(device_->deviceId());
    }

    XsResultValue lastResult() const
    {
        ensure_valid();
        return device_->lastResult();
    }

    int last_result() const
    {
        return static_cast<int>(lastResult());
    }

    std::string lastResultText() const
    {
        ensure_valid();
        return xs_to_std(device_->lastResultText());
    }

    XsDeviceState deviceState() const
    {
        ensure_valid();
        return device_->deviceState();
    }

    XsVersion firmwareVersion() const
    {
        ensure_valid();
        return device_->firmwareVersion();
    }

private:
    void ensure_valid() const
    {
        if (!device_) {
            throw std::runtime_error("Invalid XsDotUsbDevice handle");
        }
    }

    std::shared_ptr<ConnectionManagerHolder> owner_;
    XsDotUsbDevice* device_{nullptr};
};

class PyXsDotCallback : public XsDotCallback {
public:
    using XsDotCallback::XsDotCallback;

protected:
    void onAdvertisementFound(const XsPortInfo* portInfo) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onAdvertisementFound")) {
            if (portInfo) {
                override(PortInfo(*portInfo));
            } else {
                override(py::none());
            }
        }
    }

    void onBatteryUpdated(XsDotDevice* device, int batteryLevel, int chargingStatus) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onBatteryUpdated")) {
            if (device) {
                override(DotDevice(nullptr, device), batteryLevel, chargingStatus);
            } else {
                override(py::none(), batteryLevel, chargingStatus);
            }
        }
    }

    void onLiveDataAvailable(XsDotDevice* device, const XsDataPacket* packet) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onLiveDataAvailable")) {
            py::object device_arg = device ? py::cast(DotDevice(nullptr, device)) : py::none();
            py::object packet_arg = packet ? py::cast(DataPacket(*packet)) : py::none();
            override(device_arg, packet_arg);
        }
    }

    void onProgressUpdated(XsDotDevice* device, int current, int total, const XsString* identifier) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onProgressUpdated")) {
            py::object device_arg = device ? py::cast(DotDevice(nullptr, device)) : py::none();
            py::object identifier_arg = identifier ? py::cast(xs_to_std(*identifier)) : py::none();
            override(device_arg, current, total, identifier_arg);
        }
    }

    void onDeviceUpdateDone(const XsPortInfo* portInfo, XsDotFirmwareUpdateResult result) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onDeviceUpdateDone")) {
            py::object port_arg = portInfo ? py::cast(PortInfo(*portInfo)) : py::none();
            override(port_arg, static_cast<int>(result));
        }
    }

    void onError(XsResultValue result, const XsString* error) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onError")) {
            py::object error_arg = error ? py::cast(xs_to_std(*error)) : py::none();
            override(static_cast<int>(result), error_arg);
        }
    }

    void onRecordingStopped(XsDotDevice* device) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onRecordingStopped")) {
            override(device ? py::cast(DotDevice(nullptr, device)) : py::none());
        }
    }

    void onDeviceStateChanged(XsDotDevice* device, XsDeviceState newState, XsDeviceState oldState) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onDeviceStateChanged")) {
            py::object device_arg = device ? py::cast(DotDevice(nullptr, device)) : py::none();
            override(device_arg, static_cast<int>(newState), static_cast<int>(oldState));
        }
    }

    void onButtonClicked(XsDotDevice* device, uint32_t timestamp) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onButtonClicked")) {
            override(device ? py::cast(DotDevice(nullptr, device)) : py::none(), timestamp);
        }
    }

    void onProgressUpdated(XsDotUsbDevice* device, int current, int total, const XsString* identifier) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onProgressUpdated")) {
            py::object device_arg = device ? py::cast(UsbDevice(nullptr, device)) : py::none();
            py::object identifier_arg = identifier ? py::cast(xs_to_std(*identifier)) : py::none();
            override(device_arg, current, total, identifier_arg);
        }
    }

    void onRecordedDataAvailable(XsDotDevice* device, const XsDataPacket* packet) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onRecordedDataAvailable")) {
            py::object device_arg = device ? py::cast(DotDevice(nullptr, device)) : py::none();
            py::object packet_arg = packet ? py::cast(DataPacket(*packet)) : py::none();
            override(device_arg, packet_arg);
        }
    }

    void onRecordedDataDone(XsDotDevice* device) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onRecordedDataDone")) {
            override(device ? py::cast(DotDevice(nullptr, device)) : py::none());
        }
    }

    void onRecordedDataAvailable(XsDotUsbDevice* device, const XsDataPacket* packet) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onRecordedDataAvailable")) {
            py::object device_arg = device ? py::cast(UsbDevice(nullptr, device)) : py::none();
            py::object packet_arg = packet ? py::cast(DataPacket(*packet)) : py::none();
            override(device_arg, packet_arg);
        }
    }

    void onRecordedDataDone(XsDotUsbDevice* device) override
    {
        py::gil_scoped_acquire gil;
        if (auto override = py::get_override(this, "onRecordedDataDone")) {
            override(device ? py::cast(UsbDevice(nullptr, device)) : py::none());
        }
    }
};

class ConnectionManager {
public:
    ConnectionManager()
        : holder_(std::make_shared<ConnectionManagerHolder>())
    {
    }

    static XsVersion version()
    {
        return XsDotConnectionManager::version();
    }

    static std::string sdk_version()
    {
        return xs_to_std(version().toString());
    }

    void reset() const
    {
        holder_->get()->reset();
    }

    std::vector<std::string> get_available_bluetooth_adapters() const
    {
        XsStringArray adapters = holder_->get()->getAvailableBluetoothAdapters();
        std::vector<std::string> out;
        out.reserve(static_cast<size_t>(adapters.size()));
        for (XsSize i = 0; i < adapters.size(); ++i) {
            out.emplace_back(xs_to_std(adapters.at(i)));
        }
        return out;
    }

    bool set_preferred_bluetooth_adapter(const std::string& adapter_name) const
    {
        return holder_->get()->setPreferredBluetoothAdapter(std_to_xs(adapter_name));
    }

    bool enable_device_detection() const
    {
        return holder_->get()->enableDeviceDetection();
    }

    void disable_device_detection() const
    {
        holder_->get()->disableDeviceDetection();
    }

    std::vector<PortInfo> detect_usb_devices() const
    {
        XsPortInfoArray ports = holder_->get()->detectUsbDevices();
        std::vector<PortInfo> out;
        out.reserve(static_cast<size_t>(ports.size()));
        for (XsSize i = 0; i < ports.size(); ++i) {
            out.emplace_back(ports.at(i));
        }
        return out;
    }

    bool open_port(PortInfo& port) const
    {
        return holder_->get()->openPort(port.native());
    }

    void close_port(const PortInfo& port) const
    {
        holder_->get()->closePort(port.native());
    }

    DotDevice device_from_port(const PortInfo& port) const
    {
        return DotDevice(holder_, holder_->get()->device(port.native().deviceId()));
    }

    DotDevice device_from_id(const DeviceId& device_id) const
    {
        return DotDevice(holder_, holder_->get()->device(device_id.native()));
    }

    UsbDevice usb_device_from_port(const PortInfo& port) const
    {
        return UsbDevice(holder_, holder_->get()->usbDevice(port.native().deviceId()));
    }

    UsbDevice usb_device_from_id(const DeviceId& device_id) const
    {
        return UsbDevice(holder_, holder_->get()->usbDevice(device_id.native()));
    }

    bool start_logging() const
    {
        return holder_->get()->startLogging();
    }

    bool stop_logging() const
    {
        return holder_->get()->stopLogging();
    }

    bool close_log_file() const
    {
        return holder_->get()->closeLogFile();
    }

    bool start_sync(const std::string& root_node_mac) const
    {
        return holder_->get()->startSync(std_to_xs(root_node_mac));
    }

    bool stop_sync() const
    {
        return holder_->get()->stopSync();
    }

    void close() const
    {
        holder_->get()->close();
    }

    XsResultValue lastResult() const
    {
        return holder_->get()->lastResult();
    }

    int last_result() const
    {
        return static_cast<int>(lastResult());
    }

    std::string lastResultText() const
    {
        return xs_to_std(holder_->get()->lastResultText());
    }

    std::string last_result_text() const
    {
        return lastResultText();
    }

    void add_xs_dot_callback_handler(const std::shared_ptr<PyXsDotCallback>& callback, bool chain = true)
    {
        holder_->get()->addXsDotCallbackHandler(callback.get(), chain);
        callback_refs_.push_back(callback);
    }

    void remove_xs_dot_callback_handler(const std::shared_ptr<PyXsDotCallback>& callback, bool chain = true)
    {
        holder_->get()->removeXsDotCallbackHandler(callback.get(), chain);
        auto end = std::remove(callback_refs_.begin(), callback_refs_.end(), callback);
        callback_refs_.erase(end, callback_refs_.end());
    }

private:
    std::shared_ptr<ConnectionManagerHolder> holder_;
    std::vector<std::shared_ptr<PyXsDotCallback>> callback_refs_;
};

}  // namespace

PYBIND11_MODULE(_core, m)
{
    m.doc() = "Python bindings for Movella Xsens DOT PC SDK";
    py::class_<XsVersion>(m, "Version")
        .def(py::init([](int major, int minor, int revision, int build, int repos_version, const std::string& extra) {
            return XsVersion(major, minor, revision, build, repos_version, std_to_xs(extra));
        }),
            py::arg("major") = 0,
            py::arg("minor") = 0,
            py::arg("revision") = 0,
            py::arg("build") = 0,
            py::arg("repos_version") = 0,
            py::arg("extra") = "")
        .def("empty", &XsVersion::empty)
        .def_property_readonly("major", &XsVersion::major)
        .def_property_readonly("minor", &XsVersion::minor)
        .def_property_readonly("revision", &XsVersion::revision)
        .def_property_readonly("build", &XsVersion::build)
        .def_property_readonly("repos_version", &XsVersion::reposVersion)
        .def_property_readonly("extra", [](const XsVersion& self) { return xs_to_std(self.extra()); })
        .def("to_string", [](const XsVersion& self) { return xs_to_std(self.toString()); })
        .def("to_simple_string", [](const XsVersion& self) { return xs_to_std(self.toSimpleString()); })
        .def("toXsString", [](const XsVersion& self) { return xs_to_std(self.toString()); })
        .def("toSimpleString", [](const XsVersion& self) { return xs_to_std(self.toSimpleString()); });

    py::class_<DeviceId>(m, "XsDeviceId")
        .def(py::init<>())
        .def(py::init<const std::string&>(), py::arg("value"))
        .def("toXsString", &DeviceId::to_xs_string)
        .def("toString", &DeviceId::to_string)
        .def("fromString", &DeviceId::from_string, py::arg("value"))
        .def("__str__", &DeviceId::to_string);

    py::class_<PortInfo>(m, "PortInfo")
        .def(py::init<>())
        .def("portName", [](const PortInfo& self) { return xs_to_std(self.native().portName()); })
        .def("setPortName", [](PortInfo& self, const std::string& value) { self.native().setPortName(std_to_xs(value)); })
        .def("deviceId", [](const PortInfo& self) { return DeviceId(self.native().deviceId()); })
        .def("baudrate", [](const PortInfo& self) { return XsBaud_rateToNumeric(self.native().baudrate()); })
        .def("setBaudrate", [](PortInfo& self, int value) { self.native().setBaudrate(XsBaud_numericToRate(value)); })
        .def("isUsb", [](const PortInfo& self) { return self.native().isUsb(); })
        .def("isBluetooth", [](const PortInfo& self) { return self.native().isBluetooth(); })
        .def("isNetwork", [](const PortInfo& self) { return self.native().isNetwork(); })
        .def("bluetoothAddress", [](const PortInfo& self) { return xs_to_std(self.native().bluetoothAddress()); })
        .def("networkServiceName", [](const PortInfo& self) { return xs_to_std(self.native().networkServiceName()); })
        .def_property("port_name",
            [](const PortInfo& self) { return xs_to_std(self.native().portName()); },
            [](PortInfo& self, const std::string& value) { self.native().setPortName(std_to_xs(value)); })
        .def_property_readonly("device_id", [](const PortInfo& self) { return xs_to_std(self.native().deviceId().toString()); });

    py::class_<Euler>(m, "XsEuler")
        .def(py::init<>())
        .def("empty", [](const Euler& self) { return self.native().empty(); })
        .def("x", [](const Euler& self) { return self.native().x(); })
        .def("y", [](const Euler& self) { return self.native().y(); })
        .def("z", [](const Euler& self) { return self.native().z(); });

    py::class_<Vector>(m, "XsVector")
        .def(py::init<>())
        .def("empty", &Vector::empty)
        .def("size", &Vector::size)
        .def("__len__", &Vector::size)
        .def("__getitem__", [](const Vector& self, size_t index) {
            return self.at(index);
        })
        .def("x", [](const Vector& self) { return self.at(0); })
        .def("y", [](const Vector& self) { return self.at(1); })
        .def("z", [](const Vector& self) { return self.at(2); })
        .def("toList", [](const Vector& self) {
            std::vector<double> values;
            values.reserve(self.size());
            for (size_t i = 0; i < self.size(); ++i) {
                values.push_back(self.at(i));
            }
            return values;
        });

    py::class_<Quaternion>(m, "XsQuaternion")
        .def(py::init<>())
        .def("empty", [](const Quaternion& self) { return self.native().empty(); })
        .def("w", [](const Quaternion& self) { return self.native().w(); })
        .def("x", [](const Quaternion& self) { return self.native().x(); })
        .def("y", [](const Quaternion& self) { return self.native().y(); })
        .def("z", [](const Quaternion& self) { return self.native().z(); })
        .def("toList", [](const Quaternion& self) {
            return std::vector<double>{self.native().w(), self.native().x(), self.native().y(), self.native().z()};
        });

    py::class_<Matrix>(m, "XsMatrix")
        .def(py::init<>())
        .def("empty", [](const Matrix& self) { return self.native().empty(); })
        .def("rows", [](const Matrix& self) { return static_cast<size_t>(self.native().rows()); })
        .def("cols", [](const Matrix& self) { return static_cast<size_t>(self.native().cols()); })
        .def("value", [](const Matrix& self, size_t row, size_t col) {
            return self.native().value(static_cast<XsSize>(row), static_cast<XsSize>(col));
        }, py::arg("row"), py::arg("col"))
        .def("toList", [](const Matrix& self) {
            std::vector<std::vector<double>> rows;
            rows.reserve(static_cast<size_t>(self.native().rows()));
            for (XsSize r = 0; r < self.native().rows(); ++r) {
                std::vector<double> row;
                row.reserve(static_cast<size_t>(self.native().cols()));
                for (XsSize c = 0; c < self.native().cols(); ++c) {
                    row.push_back(self.native().value(r, c));
                }
                rows.push_back(std::move(row));
            }
            return rows;
        });

    py::class_<CalibratedData>(m, "XsCalibratedData")
        .def(py::init<>())
        .def("acc", [](const CalibratedData& self) { return Vector(XsVector(self.native().m_acc)); })
        .def("gyr", [](const CalibratedData& self) { return Vector(XsVector(self.native().m_gyr)); })
        .def("mag", [](const CalibratedData& self) { return Vector(XsVector(self.native().m_mag)); });

    py::class_<Pressure>(m, "XsPressure")
        .def(py::init<>())
        .def("pressure", [](const Pressure& self) { return self.native().m_pressure; })
        .def("pressureAge", [](const Pressure& self) { return self.native().m_pressureAge; });

    py::class_<AnalogInData>(m, "XsAnalogInData")
        .def(py::init<>())
        .def("data", [](const AnalogInData& self) { return self.native().m_data; });

    py::class_<Range>(m, "XsRange")
        .def(py::init<>())
        .def("first", [](const Range& self) { return self.native().first(); })
        .def("last", [](const Range& self) { return self.native().last(); })
        .def("count", [](const Range& self) { return self.native().count(); })
        .def("interval", [](const Range& self) { return self.native().interval(); })
        .def("contains", [](const Range& self, int value) { return self.native().contains(value); }, py::arg("value"))
        .def("empty", [](const Range& self) { return self.native().empty(); });

    py::class_<TimeInfo>(m, "XsTimeInfo")
        .def(py::init<>())
        .def("nano", [](const TimeInfo& self) { return self.native().m_nano; })
        .def("year", [](const TimeInfo& self) { return self.native().m_year; })
        .def("month", [](const TimeInfo& self) { return self.native().m_month; })
        .def("day", [](const TimeInfo& self) { return self.native().m_day; })
        .def("hour", [](const TimeInfo& self) { return self.native().m_hour; })
        .def("minute", [](const TimeInfo& self) { return self.native().m_minute; })
        .def("second", [](const TimeInfo& self) { return self.native().m_second; })
        .def("valid", [](const TimeInfo& self) { return self.native().m_valid; })
        .def("utcOffset", [](const TimeInfo& self) { return self.native().m_utcOffset; });

    py::class_<FilterProfile>(m, "XsFilterProfile")
        .def(py::init<>())
        .def("empty", [](const FilterProfile& self) {
            XsFilterProfile value = self.native();
            return value.empty();
        })
        .def("label", [](const FilterProfile& self) { return std::string(self.native().label()); })
        .def("toXsString", [](const FilterProfile& self) {
            XsFilterProfile value = self.native();
            return xs_to_std(value.toString());
        });

    py::class_<RecordingTimeInfo>(m, "RecordingTimeInfo")
        .def_property_readonly("start_utc", [](const RecordingTimeInfo& self) { return self.native().startUTC(); })
        .def_property_readonly("total_recording_time", [](const RecordingTimeInfo& self) { return self.native().totalRecordingTime(); })
        .def_property_readonly("remaining_recording_time", [](const RecordingTimeInfo& self) { return self.native().remainingRecordingTime(); })
        .def("startUTC", [](const RecordingTimeInfo& self) { return self.native().startUTC(); })
        .def("totalRecordingTime", [](const RecordingTimeInfo& self) { return self.native().totalRecordingTime(); })
        .def("remainingRecordingTime", [](const RecordingTimeInfo& self) { return self.native().remainingRecordingTime(); });

    py::class_<RecordingInfo>(m, "RecordingInfo")
        .def_property_readonly("start_utc", [](const RecordingInfo& self) { return self.native().startUTC(); })
        .def_property_readonly("total_recording_time", [](const RecordingInfo& self) { return self.native().totalRecordingTime(); })
        .def_property_readonly("storage_size", [](const RecordingInfo& self) { return self.native().storageSize(); })
        .def("empty", [](const RecordingInfo& self) { return self.native().empty(); })
        .def("startUTC", [](const RecordingInfo& self) { return self.native().startUTC(); })
        .def("totalRecordingTime", [](const RecordingInfo& self) { return self.native().totalRecordingTime(); })
        .def("storageSize", [](const RecordingInfo& self) { return self.native().storageSize(); });

    py::class_<IntArray>(m, "XsIntArray")
        .def(py::init<>())
        .def("push_back", &IntArray::push_back, py::arg("value"))
        .def("size", &IntArray::size)
        .def("__len__", &IntArray::size)
        .def("__getitem__", [](const IntArray& self, size_t index) {
            if (index >= self.size()) {
                throw py::index_error();
            }
            return self.at(index);
        })
        .def("__str__", [](const IntArray& self) {
            std::string out = "[";
            for (size_t i = 0; i < self.size(); ++i) {
                if (i != 0) {
                    out += ", ";
                }
                out += std::to_string(self.at(i));
            }
            out += "]";
            return out;
        });

    py::class_<XsTimeStamp>(m, "XsTimeStamp")
        .def(py::init<int64_t>(), py::arg("t") = 0)
        .def("msTime", &XsTimeStamp::msTime)
        .def("setMsTime", &XsTimeStamp::setMsTime, py::arg("t"))
        .def("secTime", &XsTimeStamp::secTime)
        .def("setSecTime", &XsTimeStamp::setSecTime, py::arg("t"))
        .def("toXsString", [](const XsTimeStamp& self) { return xs_to_std(self.toString()); })
        .def("utcToLocalTime", py::overload_cast<>(&XsTimeStamp::utcToLocalTime, py::const_))
        .def("localToUtcTime", py::overload_cast<>(&XsTimeStamp::localToUtcTime, py::const_))
        .def_static("now", &XsTimeStamp::now)
        .def_static("nowMs", &XsTimeStamp::nowMs)
        .def_static("maxValue", &XsTimeStamp::maxValue);

    py::class_<DataPacket>(m, "XsDataPacket")
        .def(py::init<>())
        .def(py::init<const DataPacket&>())
        .def("empty", [](const DataPacket& self) { return self.native().empty(); })
        .def("itemCount", [](const DataPacket& self) { return static_cast<size_t>(self.native().itemCount()); })
        .def("deviceId", [](const DataPacket& self) { return DeviceId(self.native().deviceId()); })
        .def("timeOfArrival", [](const DataPacket& self) { return self.native().timeOfArrival(); })
        .def("estimatedTimeOfSampling", [](const DataPacket& self) { return self.native().estimatedTimeOfSampling(); })
        .def("packetId", [](const DataPacket& self) { return self.native().packetId(); })
        .def("rawAccelerationConverted", [](const DataPacket& self) { return Vector(self.native().rawAccelerationConverted()); })
        .def("containsRawAcceleration", [](const DataPacket& self) { return self.native().containsRawAcceleration(); })
        .def("rawGyroscopeDataConverted", [](const DataPacket& self) { return Vector(self.native().rawGyroscopeDataConverted()); })
        .def("containsRawGyroscopeData", [](const DataPacket& self) { return self.native().containsRawGyroscopeData(); })
        .def("rawGyroscopeTemperatureDataConverted", [](const DataPacket& self) { return Vector(self.native().rawGyroscopeTemperatureDataConverted()); })
        .def("containsRawGyroscopeTemperatureData", [](const DataPacket& self) { return self.native().containsRawGyroscopeTemperatureData(); })
        .def("rawMagneticFieldConverted", [](const DataPacket& self) { return Vector(self.native().rawMagneticFieldConverted()); })
        .def("containsRawMagneticField", [](const DataPacket& self) { return self.native().containsRawMagneticField(); })
        .def("rawTemperature", [](const DataPacket& self) { return self.native().rawTemperature(); })
        .def("containsRawTemperature", [](const DataPacket& self) { return self.native().containsRawTemperature(); })
        .def("velocityIncrement", [](const DataPacket& self) { return Vector(self.native().velocityIncrement()); })
        .def("containsVelocityIncrement", [](const DataPacket& self) { return self.native().containsVelocityIncrement(); })
        .def("calibratedAcceleration", [](const DataPacket& self) { return Vector(self.native().calibratedAcceleration()); })
        .def("containsCalibratedAcceleration", [](const DataPacket& self) { return self.native().containsCalibratedAcceleration(); })
        .def("orientationIncrement", [](const DataPacket& self) { return Quaternion(self.native().orientationIncrement()); })
        .def("containsOrientationIncrement", [](const DataPacket& self) { return self.native().containsOrientationIncrement(); })
        .def("calibratedGyroscopeData", [](const DataPacket& self) { return Vector(self.native().calibratedGyroscopeData()); })
        .def("containsCalibratedGyroscopeData", [](const DataPacket& self) { return self.native().containsCalibratedGyroscopeData(); })
        .def("calibratedMagneticField", [](const DataPacket& self) { return Vector(self.native().calibratedMagneticField()); })
        .def("containsCalibratedMagneticField", [](const DataPacket& self) { return self.native().containsCalibratedMagneticField(); })
        .def("correctedMagneticField", [](const DataPacket& self) { return Vector(self.native().correctedMagneticField()); })
        .def("containsCorrectedMagneticField", [](const DataPacket& self) { return self.native().containsCorrectedMagneticField(); })
        .def("calibratedData", [](const DataPacket& self) { return CalibratedData(self.native().calibratedData()); })
        .def("containsCalibratedData", [](const DataPacket& self) { return self.native().containsCalibratedData(); })
        .def("orientationQuaternion", [](const DataPacket& self) { return Quaternion(self.native().orientationQuaternion()); })
        .def("sampleTimeFine", [](const DataPacket& self) { return self.native().sampleTimeFine(); })
        .def("containsSampleTimeFine", [](const DataPacket& self) { return self.native().containsSampleTimeFine(); })
        .def("sampleTimeCoarse", [](const DataPacket& self) { return self.native().sampleTimeCoarse(); })
        .def("containsSampleTimeCoarse", [](const DataPacket& self) { return self.native().containsSampleTimeCoarse(); })
        .def("sampleTime64", [](const DataPacket& self) { return self.native().sampleTime64(); })
        .def("containsSampleTime64", [](const DataPacket& self) { return self.native().containsSampleTime64(); })
        .def("packetCounter8", [](const DataPacket& self) { return self.native().packetCounter8(); })
        .def("containsPacketCounter8", [](const DataPacket& self) { return self.native().containsPacketCounter8(); })
        .def("packetCounter", [](const DataPacket& self) { return self.native().packetCounter(); })
        .def("containsPacketCounter", [](const DataPacket& self) { return self.native().containsPacketCounter(); })
        .def("packetCounter32", [](const DataPacket& self) { return self.native().packetCounter32(); })
        .def("containsPacketCounter32", [](const DataPacket& self) { return self.native().containsPacketCounter32(); })
        .def("freeAcceleration", [](const DataPacket& self) { return Vector(self.native().freeAcceleration()); })
        .def("containsFreeAcceleration", [](const DataPacket& self) { return self.native().containsFreeAcceleration(); })
        .def("temperature", [](const DataPacket& self) { return self.native().temperature(); })
        .def("containsTemperature", [](const DataPacket& self) { return self.native().containsTemperature(); })
        .def("pressure", [](const DataPacket& self) { return Pressure(self.native().pressure()); })
        .def("containsPressure", [](const DataPacket& self) { return self.native().containsPressure(); })
        .def("containsPressureAge", [](const DataPacket& self) { return self.native().containsPressureAge(); })
        .def("analogIn1Data", [](const DataPacket& self) { return AnalogInData(self.native().analogIn1Data()); })
        .def("containsAnalogIn1Data", [](const DataPacket& self) { return self.native().containsAnalogIn1Data(); })
        .def("analogIn2Data", [](const DataPacket& self) { return AnalogInData(self.native().analogIn2Data()); })
        .def("containsAnalogIn2Data", [](const DataPacket& self) { return self.native().containsAnalogIn2Data(); })
        .def("positionLLA", [](const DataPacket& self) { return Vector(self.native().positionLLA()); })
        .def("containsPositionLLA", [](const DataPacket& self) { return self.native().containsPositionLLA(); })
        .def("latitudeLongitude", [](const DataPacket& self) { return Vector(self.native().latitudeLongitude()); })
        .def("containsLatitudeLongitude", [](const DataPacket& self) { return self.native().containsLatitudeLongitude(); })
        .def("altitude", [](const DataPacket& self) { return self.native().altitude(); })
        .def("containsAltitude", [](const DataPacket& self) { return self.native().containsAltitude(); })
        .def("altitudeMsl", [](const DataPacket& self) { return self.native().altitudeMsl(); })
        .def("containsAltitudeMsl", [](const DataPacket& self) { return self.native().containsAltitudeMsl(); })
        .def("velocity", [](const DataPacket& self) { return Vector(self.native().velocity()); })
        .def("containsVelocity", [](const DataPacket& self) { return self.native().containsVelocity(); })
        .def("velocityIdentifier", [](const DataPacket& self) { return static_cast<int>(self.native().velocityIdentifier()); })
        .def("coordinateSystemVelocity", [](const DataPacket& self) { return static_cast<int>(self.native().coordinateSystemVelocity()); })
        .def("utcTime", [](const DataPacket& self) { return TimeInfo(self.native().utcTime()); })
        .def("containsUtcTime", [](const DataPacket& self) { return self.native().containsUtcTime(); })
        .def("frameRange", [](const DataPacket& self) { return Range(self.native().frameRange()); })
        .def("containsFrameRange", [](const DataPacket& self) { return self.native().containsFrameRange(); })
        .def("rssi", [](const DataPacket& self) { return self.native().rssi(); })
        .def("containsRssi", [](const DataPacket& self) { return self.native().containsRssi(); })
        .def("storedDeviceId", [](const DataPacket& self) { return DeviceId(self.native().storedDeviceId()); })
        .def("containsStoredDeviceId", [](const DataPacket& self) { return self.native().containsStoredDeviceId(); })
        .def("storedLocationId", [](const DataPacket& self) { return self.native().storedLocationId(); })
        .def("containsStoredLocationId", [](const DataPacket& self) { return self.native().containsStoredLocationId(); })
        .def("status", [](const DataPacket& self) { return self.native().status(); })
        .def("containsStatus", [](const DataPacket& self) { return self.native().containsStatus(); })
        .def("containsDetailedStatus", [](const DataPacket& self) { return self.native().containsDetailedStatus(); })
        .def("containsOrientation", [](const DataPacket& self) { return self.native().containsOrientation(); })
        .def("orientationIdentifier", [](const DataPacket& self) { return static_cast<int>(self.native().orientationIdentifier()); })
        .def("coordinateSystemOrientation", [](const DataPacket& self) { return static_cast<int>(self.native().coordinateSystemOrientation()); })
        .def("orientationEuler", [](const DataPacket& self) { return Euler(self.native().orientationEuler()); })
        .def("orientationMatrix", [](const DataPacket& self) { return Matrix(self.native().orientationMatrix()); });

    py::class_<PyXsDotCallback, std::shared_ptr<PyXsDotCallback>>(m, "XsDotCallback")
        .def(py::init<>());

    py::class_<DotDevice>(m, "DotDevice")
        .def(py::init<>())
        .def_property_readonly("valid", &DotDevice::valid)
        .def_property_readonly("firmware_version", &DotDevice::firmware_version)
        .def_property_readonly("hardware_version", &DotDevice::hardware_version)
        .def_property_readonly("build_info", &DotDevice::build_info)
        .def_property_readonly("bluetooth_address", &DotDevice::bluetooth_address)
        .def_property_readonly("product_code", &DotDevice::product_code)
        .def_property_readonly("soft_device_version", &DotDevice::soft_device_version)
        .def_property("tag_name", &DotDevice::tag_name, &DotDevice::set_tag_name)
        .def_property("output_rate", &DotDevice::output_rate, &DotDevice::set_output_rate)
        .def_property_readonly("is_charging", &DotDevice::is_charging)
        .def_property_readonly("battery_level", &DotDevice::battery_level)
        .def_property_readonly("payload_mode", &DotDevice::payload_mode)
        .def_property_readonly("recording_ack_result", &DotDevice::recording_ack_result)
        .def_property_readonly("device_id", &DotDevice::device_id)
        .def_property_readonly("port_name", &DotDevice::port_name)
        .def_property_readonly("device_state", &DotDevice::device_state)
        .def_property_readonly("last_result", &DotDevice::last_result)
        .def_property_readonly("last_result_text", &DotDevice::last_result_text)
        .def("identify", &DotDevice::identify)
        .def("power_off", &DotDevice::power_off)
        .def("set_power_on_by_usb", &DotDevice::set_power_on_by_usb, py::arg("enable"))
        .def("set_power_saving_options", &DotDevice::set_power_saving_options, py::arg("advertisement_timeout"), py::arg("connected_timeout"))
        .def("advertisement_power_saving_timeout", &DotDevice::advertisement_power_saving_timeout)
        .def("connected_power_saving_timeout", &DotDevice::connected_power_saving_timeout)
        .def("start_measurement", &DotDevice::start_measurement, py::arg("mode"), py::call_guard<py::gil_scoped_release>())
        .def("stop_measurement", &DotDevice::stop_measurement, py::call_guard<py::gil_scoped_release>())
        .def("start_recording", &DotDevice::start_recording, py::call_guard<py::gil_scoped_release>())
        .def("start_timed_recording", &DotDevice::start_timed_recording, py::arg("seconds"))
        .def("stop_recording", &DotDevice::stop_recording, py::call_guard<py::gil_scoped_release>())
        .def("erase_flash", &DotDevice::erase_flash, py::call_guard<py::gil_scoped_release>())
        .def("recording_time", &DotDevice::recording_time)
        .def("recording_count", &DotDevice::recording_count)
        .def("used_flash_size_total", &DotDevice::used_flash_size_total)
        .def("get_recording_info", &DotDevice::get_recording_info, py::arg("index"))
        .def("select_export_data", py::overload_cast<const std::vector<int>&>(&DotDevice::select_export_data, py::const_), py::arg("fields"))
        .def("select_export_data", py::overload_cast<const IntArray&>(&DotDevice::selectExportData, py::const_), py::arg("fields"))
        .def("start_export_recording", &DotDevice::start_export_recording, py::arg("index"), py::call_guard<py::gil_scoped_release>())
        .def("stop_export_recording", &DotDevice::stop_export_recording, py::call_guard<py::gil_scoped_release>())
        .def("start_sync", &DotDevice::start_sync, py::arg("root_node_mac"), py::call_guard<py::gil_scoped_release>())
        .def("stop_sync", &DotDevice::stop_sync, py::call_guard<py::gil_scoped_release>())
        .def("sync_status", &DotDevice::sync_status)
        .def("sync_result", &DotDevice::sync_result)
        .def("reset_orientation", &DotDevice::reset_orientation, py::arg("method"), py::call_guard<py::gil_scoped_release>())
        .def("check_for_firmware_update", &DotDevice::check_for_firmware_update)
        .def("check_for_firmware_rollback", &DotDevice::check_for_firmware_rollback)
        .def("start_firmware_update_from_server", &DotDevice::start_firmware_update_from_server)
        .def("start_firmware_rollback_from_server", &DotDevice::start_firmware_rollback_from_server)
        .def("start_firmware_update_from_file", &DotDevice::start_firmware_update_from_file, py::arg("firmware_file"))
        .def("start_magnetic_field_mapping", &DotDevice::startMagneticFieldMapping, py::call_guard<py::gil_scoped_release>())
        .def("stop_magnetic_field_mapping", &DotDevice::stopMagneticFieldMapping, py::call_guard<py::gil_scoped_release>())
        .def("goto_config", &DotDevice::goto_config, py::call_guard<py::gil_scoped_release>())
        .def("enable_logging", &DotDevice::enable_logging, py::arg("filename"), py::call_guard<py::gil_scoped_release>())
        .def("disable_logging", &DotDevice::disable_logging, py::call_guard<py::gil_scoped_release>())
        .def("set_log_options", &DotDevice::set_log_options, py::arg("options"))
        .def("write_device_settings_to_file", py::overload_cast<>(&DotDevice::write_device_settings_to_file, py::const_))
        .def("write_device_settings_to_file_mode", &DotDevice::write_device_settings_to_file_mode, py::arg("mode"))
        .def("port_info", &DotDevice::port_info)
        .def("firmwareVersion", &DotDevice::firmwareVersion)
        .def("hardwareVersion", &DotDevice::hardwareVersion)
        .def("buildInfo", &DotDevice::buildInfo)
        .def("bluetoothAddress", &DotDevice::bluetoothAddress)
        .def("productCode", &DotDevice::productCode)
        .def("softDeviceVersion", &DotDevice::softDeviceVersion)
        .def("deviceTagName", &DotDevice::deviceTagName)
        .def("setDeviceTagName", &DotDevice::setDeviceTagName, py::arg("tag_name"))
        .def("outputRate", &DotDevice::outputRate)
        .def("setOutputRate", &DotDevice::setOutputRate, py::arg("rate"))
        .def("setPowerOnByUsb", &DotDevice::setPowerOnByUsb, py::arg("enable"))
        .def("setPowerSavingOptions", &DotDevice::setPowerSavingOptions, py::arg("advertisement_timeout"), py::arg("connected_timeout"))
        .def("getAdvertisementPowerSavingTimeout", &DotDevice::getAdvertisementPowerSavingTimeout)
        .def("getConnectedPowerSavingTimeout", &DotDevice::getConnectedPowerSavingTimeout)
        .def("isCharging", &DotDevice::isCharging)
        .def("batteryLevel", &DotDevice::batteryLevel)
        .def("onboardFilterProfile", &DotDevice::onboardFilterProfile)
        .def("setOnboardFilterProfile", &DotDevice::setOnboardFilterProfile, py::arg("profile_type"))
        .def("getAvailableFilterProfiles", &DotDevice::getAvailableFilterProfiles)
        .def("payloadMode", &DotDevice::payloadMode)
        .def("startMeasurement", &DotDevice::startMeasurement, py::arg("mode"), py::call_guard<py::gil_scoped_release>())
        .def("stopMeasurement", &DotDevice::stopMeasurement, py::call_guard<py::gil_scoped_release>())
        .def("getRecordingAckResult", &DotDevice::getRecordingAckResult)
        .def("startRecording", &DotDevice::startRecording, py::call_guard<py::gil_scoped_release>())
        .def("startTimedRecording", &DotDevice::startTimedRecording, py::arg("seconds"))
        .def("stopRecording", &DotDevice::stopRecording, py::call_guard<py::gil_scoped_release>())
        .def("eraseFlash", &DotDevice::eraseFlash, py::call_guard<py::gil_scoped_release>())
        .def("getRecordingTime", &DotDevice::getRecordingTime)
        .def("recordingCount", &DotDevice::recordingCount)
        .def("usedFlashSizeTotal", &DotDevice::usedFlashSizeTotal)
        .def("getRecordingInfo", &DotDevice::getRecordingInfo, py::arg("index"))
        .def("selectExportData", py::overload_cast<const std::vector<int>&>(&DotDevice::selectExportData, py::const_), py::arg("fields"))
        .def("selectExportData", py::overload_cast<const IntArray&>(&DotDevice::selectExportData, py::const_), py::arg("fields"))
        .def("startExportRecording", &DotDevice::startExportRecording, py::arg("index"), py::call_guard<py::gil_scoped_release>())
        .def("stopExportRecording", &DotDevice::stopExportRecording, py::call_guard<py::gil_scoped_release>())
        .def("startSync", &DotDevice::startSync, py::arg("root_node_mac"), py::call_guard<py::gil_scoped_release>())
        .def("stopSync", &DotDevice::stopSync, py::call_guard<py::gil_scoped_release>())
        .def("getSyncStatus", &DotDevice::getSyncStatus)
        .def("getSyncResult", &DotDevice::getSyncResult)
        .def("resetOrientation", &DotDevice::resetOrientation, py::arg("method"), py::call_guard<py::gil_scoped_release>())
        .def("checkForFirmwareUpdate", &DotDevice::checkForFirmwareUpdate)
        .def("checkForFirmwareRollback", &DotDevice::checkForFirmwareRollback)
        .def("startFirmwareUpdateFromServer", &DotDevice::startFirmwareUpdateFromServer)
        .def("startFirmwareRollbackFromServer", &DotDevice::startFirmwareRollbackFromServer)
        .def("startFirmwareUpdateFromFile", &DotDevice::startFirmwareUpdateFromFile, py::arg("firmware_file"))
        .def("startMagneticFieldMapping", &DotDevice::startMagneticFieldMapping, py::call_guard<py::gil_scoped_release>())
        .def("stopMagneticFieldMapping", &DotDevice::stopMagneticFieldMapping, py::call_guard<py::gil_scoped_release>())
        .def("gotoConfig", &DotDevice::gotoConfig, py::call_guard<py::gil_scoped_release>())
        .def("enableLogging", &DotDevice::enableLogging, py::arg("filename"), py::call_guard<py::gil_scoped_release>())
        .def("disableLogging", &DotDevice::disableLogging, py::call_guard<py::gil_scoped_release>())
        .def("setLogOptions", &DotDevice::setLogOptions, py::arg("options"))
        .def("writeDeviceSettingsToFile", py::overload_cast<>(&DotDevice::writeDeviceSettingsToFile, py::const_))
        .def("writeDeviceSettingsToFile", py::overload_cast<XsPayloadMode>(&DotDevice::writeDeviceSettingsToFile, py::const_), py::arg("mode"))
        .def("portName", &DotDevice::portName)
        .def("portInfo", &DotDevice::portInfo)
        .def("deviceId", &DotDevice::deviceId)
        .def("lastResult", &DotDevice::last_result)
        .def("lastResultText", &DotDevice::lastResultText)
        .def("deviceState", &DotDevice::deviceState);

    py::class_<UsbDevice>(m, "UsbDevice")
        .def(py::init<>())
        .def("productCode", &UsbDevice::productCode)
        .def("bluetoothAddress", &UsbDevice::bluetoothAddress)
        .def("deviceTagName", &UsbDevice::deviceTagName)
        .def("serialNumber", &UsbDevice::serialNumber)
        .def("eraseFlash", &UsbDevice::eraseFlash, py::call_guard<py::gil_scoped_release>())
        .def("recordingCount", &UsbDevice::recordingCount)
        .def("usedFlashSizeTotal", &UsbDevice::usedFlashSizeTotal)
        .def("getRecordingInfo", &UsbDevice::getRecordingInfo, py::arg("index"))
        .def("selectExportData", py::overload_cast<const std::vector<int>&>(&UsbDevice::selectExportData, py::const_), py::arg("fields"))
        .def("selectExportData", py::overload_cast<const IntArray&>(&UsbDevice::selectExportData, py::const_), py::arg("fields"))
        .def("startExportRecording", &UsbDevice::startExportRecording, py::arg("index"), py::call_guard<py::gil_scoped_release>())
        .def("stopExportRecording", &UsbDevice::stopExportRecording, py::call_guard<py::gil_scoped_release>())
        .def("enableLogging", &UsbDevice::enableLogging, py::arg("filename"), py::call_guard<py::gil_scoped_release>())
        .def("disableLogging", &UsbDevice::disableLogging, py::call_guard<py::gil_scoped_release>())
        .def("setLogOptions", &UsbDevice::setLogOptions, py::arg("options"))
        .def("portName", &UsbDevice::portName)
        .def("portInfo", &UsbDevice::portInfo)
        .def("deviceId", &UsbDevice::deviceId)
        .def("lastResult", &UsbDevice::last_result)
        .def("lastResultText", &UsbDevice::lastResultText)
        .def("deviceState", &UsbDevice::deviceState)
        .def("firmwareVersion", &UsbDevice::firmwareVersion);

    py::class_<ConnectionManager>(m, "ConnectionManager")
        .def(py::init<>())
        .def_static("sdk_version", &ConnectionManager::sdk_version)
        .def_static("version", &ConnectionManager::version)
        .def("reset", &ConnectionManager::reset)
        .def("get_available_bluetooth_adapters", &ConnectionManager::get_available_bluetooth_adapters)
        .def("set_preferred_bluetooth_adapter", &ConnectionManager::set_preferred_bluetooth_adapter, py::arg("adapter_name"))
        .def("enable_device_detection", &ConnectionManager::enable_device_detection, py::call_guard<py::gil_scoped_release>())
        .def("disable_device_detection", &ConnectionManager::disable_device_detection, py::call_guard<py::gil_scoped_release>())
        .def("detect_usb_devices", &ConnectionManager::detect_usb_devices, py::call_guard<py::gil_scoped_release>())
        .def("open_port", &ConnectionManager::open_port, py::arg("port"), py::call_guard<py::gil_scoped_release>())
        .def("close_port", &ConnectionManager::close_port, py::arg("port"), py::call_guard<py::gil_scoped_release>())
        .def("device_from_port", &ConnectionManager::device_from_port, py::arg("port"))
        .def("device_from_id", &ConnectionManager::device_from_id, py::arg("device_id"))
        .def("usb_device_from_port", &ConnectionManager::usb_device_from_port, py::arg("port"))
        .def("usb_device_from_id", &ConnectionManager::usb_device_from_id, py::arg("device_id"))
        .def("start_logging", &ConnectionManager::start_logging, py::call_guard<py::gil_scoped_release>())
        .def("stop_logging", &ConnectionManager::stop_logging, py::call_guard<py::gil_scoped_release>())
        .def("close_log_file", &ConnectionManager::close_log_file, py::call_guard<py::gil_scoped_release>())
        .def("start_sync", &ConnectionManager::start_sync, py::arg("root_node_mac"), py::call_guard<py::gil_scoped_release>())
        .def("stop_sync", &ConnectionManager::stop_sync, py::call_guard<py::gil_scoped_release>())
        .def("close", &ConnectionManager::close, py::call_guard<py::gil_scoped_release>())
        .def_property_readonly("last_result", &ConnectionManager::last_result)
        .def_property_readonly("last_result_text", &ConnectionManager::last_result_text)
        .def("getAvailableBluetoothAdapters", &ConnectionManager::get_available_bluetooth_adapters)
        .def("setPreferredBluetoothAdapter", &ConnectionManager::set_preferred_bluetooth_adapter, py::arg("adapter_name"))
        .def("enableDeviceDetection", &ConnectionManager::enable_device_detection, py::call_guard<py::gil_scoped_release>())
        .def("disableDeviceDetection", &ConnectionManager::disable_device_detection, py::call_guard<py::gil_scoped_release>())
        .def("detectUsbDevices", &ConnectionManager::detect_usb_devices, py::call_guard<py::gil_scoped_release>())
        .def("openPort", &ConnectionManager::open_port, py::arg("port"), py::call_guard<py::gil_scoped_release>())
        .def("closePort", &ConnectionManager::close_port, py::arg("port"), py::call_guard<py::gil_scoped_release>())
        .def("device", &ConnectionManager::device_from_id, py::arg("device_id"))
        .def("usbDevice", &ConnectionManager::usb_device_from_id, py::arg("device_id"))
        .def("startLogging", &ConnectionManager::start_logging, py::call_guard<py::gil_scoped_release>())
        .def("stopLogging", &ConnectionManager::stop_logging, py::call_guard<py::gil_scoped_release>())
        .def("closeLogFile", &ConnectionManager::close_log_file, py::call_guard<py::gil_scoped_release>())
        .def("startSync", &ConnectionManager::start_sync, py::arg("root_node_mac"), py::call_guard<py::gil_scoped_release>())
        .def("stopSync", &ConnectionManager::stop_sync, py::call_guard<py::gil_scoped_release>())
        .def("lastResult", &ConnectionManager::last_result)
        .def("lastResultText", &ConnectionManager::lastResultText)
        .def("addXsDotCallbackHandler", &ConnectionManager::add_xs_dot_callback_handler, py::arg("callback"), py::arg("chain") = true)
        .def("removeXsDotCallbackHandler", &ConnectionManager::remove_xs_dot_callback_handler, py::arg("callback"), py::arg("chain") = true);

    py::enum_<XsPayloadMode>(m, "PayloadMode")
        .value("Undefined", XsPayloadMode::Undefined)
        .value("HighFidelitywMag", XsPayloadMode::HighFidelitywMag)
        .value("ExtendedQuaternion", XsPayloadMode::ExtendedQuaternion)
        .value("CompleteQuaternion", XsPayloadMode::CompleteQuaternion)
        .value("OrientationEuler", XsPayloadMode::OrientationEuler)
        .value("OrientationQuaternion", XsPayloadMode::OrientationQuaternion)
        .value("FreeAcceleration", XsPayloadMode::FreeAcceleration)
        .value("ExtendedEuler", XsPayloadMode::ExtendedEuler)
        .value("MFM", XsPayloadMode::MFM)
        .value("CompleteEuler", XsPayloadMode::CompleteEuler)
        .value("HighFidelity", XsPayloadMode::HighFidelity)
        .value("DeltaQuantitieswMag", XsPayloadMode::DeltaQuantitieswMag)
        .value("DeltaQuantities", XsPayloadMode::DeltaQuantities)
        .value("RateQuantitieswMag", XsPayloadMode::RateQuantitieswMag)
        .value("RateQuantities", XsPayloadMode::RateQuantities)
        .value("CustomMode1", XsPayloadMode::CustomMode1)
        .value("CustomMode2", XsPayloadMode::CustomMode2)
        .value("CustomMode3", XsPayloadMode::CustomMode3)
        .value("CustomMode4", XsPayloadMode::CustomMode4)
        .value("CustomMode5", XsPayloadMode::CustomMode5);

    py::enum_<XsRecordingAcknowledgeResult>(m, "RecordingAcknowledgeResult")
        .value("Success", XsRecordingAcknowledgeResult::Success)
        .value("InvalidCmd", XsRecordingAcknowledgeResult::InvalidCmd)
        .value("FlashProcessBusy", XsRecordingAcknowledgeResult::FlashProcessBusy)
        .value("IdleState", XsRecordingAcknowledgeResult::IdleState)
        .value("OnErasing", XsRecordingAcknowledgeResult::OnErasing)
        .value("OnRecording", XsRecordingAcknowledgeResult::OnRecording)
        .value("OnExportFlashInfo", XsRecordingAcknowledgeResult::OnExportFlashInfo)
        .value("OnExportRecordingFileInfo", XsRecordingAcknowledgeResult::OnExportRecordingFileInfo)
        .value("OnExportRecordingFileData", XsRecordingAcknowledgeResult::OnExportRecordingFileData)
        .value("Unknown", XsRecordingAcknowledgeResult::Unknown);

    py::enum_<XsSyncAcknowledgeResult>(m, "SyncAcknowledgeResult")
        .value("Success", XsSyncAcknowledgeResult::Success)
        .value("Failed", XsSyncAcknowledgeResult::Failed)
        .value("InvalidCmd", XsSyncAcknowledgeResult::InvalidCmd)
        .value("Busy", XsSyncAcknowledgeResult::Busy)
        .value("Started", XsSyncAcknowledgeResult::Started)
        .value("NoEnoughSample", XsSyncAcknowledgeResult::NoEnoughSample)
        .value("Reserved", XsSyncAcknowledgeResult::Reserved)
        .value("SkewTooLarge", XsSyncAcknowledgeResult::SkewTooLarge)
        .value("StartingTimingErr", XsSyncAcknowledgeResult::StartingTimingErr)
        .value("Unstarted", XsSyncAcknowledgeResult::Unstarted)
        .value("Invalid", XsSyncAcknowledgeResult::Invalid)
        .value("Unknown", XsSyncAcknowledgeResult::Unknown);

    py::enum_<XsResetMethod>(m, "ResetMethod")
        .value("StoreAlignmentMatrix", XRM_StoreAlignmentMatrix)
        .value("Heading", XRM_Heading)
        .value("Object", XRM_Object)
        .value("Inclination", XRM_Inclination)
        .value("Alignment", XRM_Alignment)
        .value("Global", XRM_Global)
        .value("DefaultHeading", XRM_DefaultHeading)
        .value("DefaultInclination", XRM_DefaultInclination)
        .value("DefaultAlignment", XRM_DefaultAlignment)
        .value("None", XRM_None);

    py::enum_<XsLogOptions>(m, "LogOptions", py::arithmetic())
        .value("Quaternion", XsLogOptions::Quaternion)
        .value("Euler", XsLogOptions::Euler)
        .value("QuaternionAndEuler", XsLogOptions::QuaternionAndEuler)
        .value("OrientationMask", XsLogOptions::OrientationMask);

    py::enum_<XsDeviceState>(m, "DeviceState")
        .value("Initial", XDS_Initial)
        .value("Config", XDS_Config)
        .value("Idle", XDS_Idle)
        .value("Measurement", XDS_Measurement)
        .value("WaitingForRecordingStart", XDS_WaitingForRecordingStart)
        .value("Recording", XDS_Recording)
        .value("FlushingData", XDS_FlushingData)
        .value("Destructing", XDS_Destructing)
        .value("Exporting", XDS_Exporting)
        .value("Synchronizing", XDS_Synchronizing);

    py::enum_<XsRecordingExportDataField>(m, "RecordingExportDataField")
        .value("Timestamp", RecordingData_Timestamp)
        .value("Quaternion", RecordingData_Quaternion)
        .value("iQ", RecordingData_iQ)
        .value("iV", RecordingData_iV)
        .value("Euler", RecordingData_Euler)
        .value("dQ", RecordingData_dQ)
        .value("dV", RecordingData_dV)
        .value("Acceleration", RecordingData_Acceleration)
        .value("AngularVelocity", RecordingData_AngularVelocity)
        .value("MagneticField", RecordingData_MagneticField)
        .value("Status", RecordingData_Status)
        .value("ClipCountAcc", RecordingData_ClipCountAcc)
        .value("ClipCountGyro", RecordingData_ClipCountGyro);

    py::enum_<XsDotFirmwareUpdateResult>(m, "DotFirmwareUpdateResult")
        .value("Success", XsDotFirmwareUpdateResult::Success)
        .value("NoUsb", XsDotFirmwareUpdateResult::NoUsb)
        .value("NoFwFile", XsDotFirmwareUpdateResult::NoFwFile)
        .value("IncorrectFwFile", XsDotFirmwareUpdateResult::IncorrectFwFile)
        .value("CommunicationFailure", XsDotFirmwareUpdateResult::CommunicationFailure)
        .value("FailedToStart", XsDotFirmwareUpdateResult::FailedToStart)
        .value("FailedToEnd", XsDotFirmwareUpdateResult::FailedToEnd)
        .value("BootloaderFail", XsDotFirmwareUpdateResult::BootloaderFail)
        .value("ErrorPreamble", XsDotFirmwareUpdateResult::ErrorPreamble)
        .value("ErrorCmd", XsDotFirmwareUpdateResult::ErrorCmd)
        .value("ErrorOperating", XsDotFirmwareUpdateResult::ErrorOperating)
        .value("ErrorPacketCrc", XsDotFirmwareUpdateResult::ErrorPacketCrc)
        .value("ErrorImageCrc", XsDotFirmwareUpdateResult::ErrorImageCrc)
        .value("ErrorIndex", XsDotFirmwareUpdateResult::ErrorIndex)
        .value("ErrorFlash", XsDotFirmwareUpdateResult::ErrorFlash)
        .value("ErrorDischarging", XsDotFirmwareUpdateResult::ErrorDischarging)
        .value("ErrorRecording", XsDotFirmwareUpdateResult::ErrorRecording)
        .value("ErrorDownloadNoCurl", XsDotFirmwareUpdateResult::ErrorDownloadNoCurl)
        .value("ErrorDownloadNoCurlPerform", XsDotFirmwareUpdateResult::ErrorDownloadNoCurlPerform)
        .value("ErrorDownloadNoCurlGetInfo", XsDotFirmwareUpdateResult::ErrorDownloadNoCurlGetInfo)
        .value("ErrorDownloadCurlEmptyContent", XsDotFirmwareUpdateResult::ErrorDownloadCurlEmptyContent)
        .value("ErrorUnknown", XsDotFirmwareUpdateResult::ErrorUnknown)
        .value("NoNewFWAvailable", XsDotFirmwareUpdateResult::NoNewFWAvailable)
        .value("InitialValue", XsDotFirmwareUpdateResult::InitialValue);

    m.def("result_to_string", [](int result) {
        return std::string(XsResultValue_toString(static_cast<XsResultValue>(result)));
    }, py::arg("result"));
    m.def("payload_mode_to_string", [](int mode) {
        return std::string(XsPayloadMode_toString(static_cast<XsPayloadMode>(mode)));
    }, py::arg("mode"));
    m.def("recording_ack_to_string", [](int result) {
        return std::string(XsRecordingAcknowledgeResult_toString(static_cast<XsRecordingAcknowledgeResult>(result)));
    }, py::arg("result"));
    m.def("sync_ack_to_string", [](int result) {
        return std::string(XsSyncAcknowledgeResult_toString(static_cast<XsSyncAcknowledgeResult>(result)));
    }, py::arg("result"));
    m.def("device_state_to_string", [](int state) {
        return std::string(device_state_to_cstr(static_cast<XsDeviceState>(state)));
    }, py::arg("state"));
    m.def("recording_export_field_to_string", [](int field) {
        return std::string(XsRecordingExportDataField_toString(static_cast<XsRecordingExportDataField>(field)));
    }, py::arg("field"));
    m.def("dot_firmware_update_result_to_string", [](int result) {
        return std::string(XsDotFirmwareUpdateResult_toString(static_cast<XsDotFirmwareUpdateResult>(result)));
    }, py::arg("result"));
    m.def("xsdotsdkDllVersion", [](XsVersion& version) {
        xsdotsdkDllVersion(&version);
    }, py::arg("version"));
    m.def("XsTimeStamp_nowMs", []() {
        return XsTimeStamp::nowMs();
    });
}
