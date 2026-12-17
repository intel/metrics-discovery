/*========================== begin_copyright_notice ============================

Copyright (C) 2023-2026 Intel Corporation

SPDX-License-Identifier: MIT

============================= end_copyright_notice ===========================*/

//     File Name:  md_driver_ifc_linux_common.h
//
//     Abstract:   C++ common implementation for Linux

#pragma once

#include "md_driver_ifc.h"

#include <mutex>
#include <shared_mutex>
#include <set>
#include <vector>
#include <condition_variable>

//////////////////////////////////////////////////////////////////////////////
//
// Description:
//     General defines used by Perf driver interface.
//
//////////////////////////////////////////////////////////////////////////////
#define MD_MAX_PATH_LENGTH                128
#define MD_PERF_GUID                      "%08x-%04x-%04x-%04x-%012" PRIx64
#define MD_PERF_GUID_LENGTH               37         // GUID is a string formatted like "%08x-%04x-%04x-%04x-%012x"
#define MD_PERF_GUID_PREFIX_STREAM        0xdf9c1d24 // static GUID prefix for storing Stream configuration
#define MD_PERF_GUID_PREFIX_QUERY_OA      0x2f01b241 // static GUID prefix for storing Query configuration
#define MD_PERF_GUID_PREFIX_QUERY_OA_MERT 0x8c3d5e9a // static GUID prefix for storing Query Mert configuration

//////////////////////////////////////////////////////////////////////////////
//
// Description:
//     Register used for reading GPU Timestamp.
//
//////////////////////////////////////////////////////////////////////////////
#define MD_TIMESTAMP_LOW_OFFSET 0x2358

//////////////////////////////////////////////////////////////////////////////
//
// Description:
//     Hardware info used in number of shading units and number of render output
//     units calculation. Based on Intel driver instrumentation files.
//
//////////////////////////////////////////////////////////////////////////////
#define MD_NUM_PIXELS_OUT_PER_CLOCK         ( 4 )
#define MD_EU_SIMD_SIZE_PER_CLOCK           ( 4 )
#define MD_L3_BANK_COUNT_PER_L3_NODE        ( 4 )
#define MD_L3_NODE_COUNT_PER_COPY_ENGINE    ( 2 )
#define MD_L3_NODE_COUNT_PER_PAIR_OF_SLICES ( 2 )
#define MD_ZPIXEL_GEOM_PIPE_PER_SLICE_1_2   ( 1 )
#define MD_ZPIXEL_PIPE_PER_SLICE            ( 2 )
#define MD_GEOMETRY_PIPE_PER_SLICE          ( 1 )
#define MD_GEOMETRY_PIPE_PER_SLICE_XE3P     ( 2 )
#define MD_GRF_PER_GRF_BLOCK                ( 32 )   // Each GRF block has 32 GRFs
#define MD_GRF_PER_EU_8                     ( 2048 ) // EU with 8 threads has 2048 GRFs
#define MD_GRF_PER_EU_10                    ( 1024 ) // EU with 10 threads has 1024 GRFs

//////////////////////////////////////////////////////////////////////////////
//
// Description:
//     Maximums which bound all supported GT. Must update as needed with new GT.
//     Based on Intel driver files.
//
//////////////////////////////////////////////////////////////////////////////
#define MD_MAX_SUBSLICE_PER_SLICE        8  // Currently max value
#define MD_MAX_SLICE                     8  // Currently max value
#define MD_MAX_DUALSUBSLICE_PER_SLICE    6  // Currently max value
#define MD_MAX_SUBSLICE_PER_DSS          2  // Currently max value
#define MD_MAX_L3_NODE                   16 // Currently max value
#define MD_MAX_L3_BANK_PER_L3_NODE_XE2   4  // Currently Xe2 value
#define MD_MAX_L3_BANK_PER_L3_NODE_NVL_S 2  // Currently NVL-S value
#define MD_MAX_L3_BANK_PER_L3_NODE_NVL_U 4  // Currently NVL-U value
#define MD_MAX_L3_BANK_PER_L3_NODE_NVLP  4  // Currently NVLP value
#define MD_MAX_L3_BANK_PER_L3_NODE_CRI   4  // Currently CRI value
#define MD_MAX_L3_NODE_PER_COPY_ENGINE   2  // Currently max value
#define MD_DUALSUBSLICE_PER_SLICE        4  // Current value
#define MD_SUBSLICE_PER_SLICE_XE2        4  // Current Xe2 value
#define MD_SUBSLICE_PER_SLICE_XE3        6  // Current Xe3 value
#define MD_SUBSLICE_PER_SLICE_NVL_S      2  // Currently NVL-S value
#define MD_SUBSLICE_PER_SLICE_NVL_U      4  // Currently NVL-U value
#define MD_SUBSLICE_PER_SLICE_NVLP       6  // Currently NVLP value
#define MD_SUBSLICE_PER_SLICE_CRI        8  // Currently CRI value
#define MD_MAX_SLICE_BMG_VER_2           5  // Currently BMG G21 value
#define MD_MAX_SLICE_BMG_VER_3           8  // Currently BMG G31 value
#define MD_MAX_SLICE_LNL                 2  // Currently LNL value
#define MD_MAX_SLICE_PTL_H               2  // Currently PTL-H value
#define MD_MAX_SLICE_PTL_U               1  // Currently PTL-U value
#define MD_MAX_SLICE_NVL_S               1  // Currently NVL-S value
#define MD_MAX_SLICE_NVL_U               1  // Currently NVL-U value
#define MD_MAX_SLICE_NVLP                2  // Currently NVLP value
#define MD_MAX_SLICE_CRI                 4  // Currently CRI value
#define MD_MAX_L3_NODE_BMG_VER_2         6  // Currently BMG G21 value
#define MD_MAX_L3_NODE_BMG_VER_3         8  // Currently BMG G31 value
#define MD_MAX_L3_NODE_LNL               2  // Currently LNL value
#define MD_MAX_L3_NODE_PTL_H             2  // Currently PTL-H value
#define MD_MAX_L3_NODE_PTL_U             1  // Currently PTL-U value
#define MD_MAX_L3_NODE_NVL_S             1  // Currently NVL-S value
#define MD_MAX_L3_NODE_NVL_U             1  // Currently NVL-U value
#define MD_MAX_L3_NODE_NVLP              2  // Currently NVLP value
#define MD_MAX_L3_NODE_CRI               8  // Currently CRI value

//////////////////////////////////////////////////////////////////////////////
//
// Description:
//     Oa buffer min/max size value
//
//////////////////////////////////////////////////////////////////////////////
#define MD_OA_BUFFER_SIZE_MIN       ( 128 * MD_KBYTE )
#define MD_OA_BUFFER_SIZE_MAX       ( 16 * MD_MBYTE )
#define MD_OA_BUFFER_SIZE_MAX_XE_HP ( 128 * MD_MBYTE )

using namespace MetricsDiscovery;

namespace MetricsDiscoveryInternal
{
    //////////////////////////////////////////////////////////////////////////////
    //
    // Enum:
    //     TGfxGtType
    //
    // Description:
    //     Based on 'GTTYPE' struct from Intel driver files, it should be in sync
    //     with that struct.
    //     ! DO NOT CHANGE THE ORDER OR INDICES !
    //
    //////////////////////////////////////////////////////////////////////////////
    typedef enum EGfxGtType
    {
        GFX_GTTYPE_GT1 = 0,
        GFX_GTTYPE_GT2 = 1,
        // 2-8 reserved
        GFX_GTTYPE_GT3 = 9,
        GFX_GTTYPE_GT4 = 10,
        GFX_GTTYPE_GT0 = 11,
        // 12-16 reserved
        GFX_GTTYPE_RESERVED_16 = 16,
        // ...
        GFX_GTTYPE_UNDEFINED, // Always at the end.
    } TGfxGtType;

    //////////////////////////////////////////////////////////////////////////////
    //
    // Enum:
    //     TDrmVersion
    //
    // Description:
    //     DRM driver version.
    //
    //////////////////////////////////////////////////////////////////////////////
    typedef enum EDrmVersion
    {
        DRM_VERSION_I915 = 0,
        DRM_VERSION_XE   = 1,
        // ...
        DRM_VERSION_UNDEFINED,
    } TDrmVersion;

    //////////////////////////////////////////////////////////////////////////////
    //
    // Enum:
    //     TSysFsType
    //
    // Description:
    //     SysFs types.
    //     Min/Max frequency files return the min/max frequency that can be set on the HW.
    //     Min/Max/Boost frequency override files return currently set frequency. Setting
    //     static frequency requires writing to all of these 3 files.
    //
    //////////////////////////////////////////////////////////////////////////////
    typedef enum ESysFsType
    {
        SYS_FS_ACT_FREQ      = 0,
        SYS_FS_MAX_FREQ      = 1,
        SYS_FS_MIN_FREQ      = 2,
        SYS_FS_MAX_FREQ_OV   = 3,
        SYS_FS_MIN_FREQ_OV   = 4,
        SYS_FS_BOOST_FREQ_OV = 5,
        // ...
        SYS_FS_UNDEFINED,
    } TSysFsType;

    //////////////////////////////////////////////////////////////////////////////
    //
    // Struct:
    //     TPlatformIndexGt
    //
    // Description:
    //     Platform index and GT pair to create a map with device id as a key.
    //
    //////////////////////////////////////////////////////////////////////////////
    typedef struct SPlatformIndexGt
    {
        SPlatformIndexGt()
            : PlatformIndex( GTDI_PLATFORM_MAX )
            , GtType( GFX_GTTYPE_UNDEFINED )
            , PlatformVersion( 0 )
        {
        }
        SPlatformIndexGt( const GTDI_PLATFORM_INDEX platformIndex, const TGfxGtType gtType )
            : PlatformIndex( platformIndex )
            , GtType( gtType )
            , PlatformVersion( 0 )
        {
        }
        SPlatformIndexGt( const GTDI_PLATFORM_INDEX platformIndex, const TGfxGtType gtType, const uint32_t platformVersion )
            : PlatformIndex( platformIndex )
            , GtType( gtType )
            , PlatformVersion( platformVersion )
        {
        }

        GTDI_PLATFORM_INDEX PlatformIndex;
        TGfxGtType          GtType;
        uint32_t            PlatformVersion;
    } TPlatformIndexGt;

    //////////////////////////////////////////////////////////////////////////////
    //
    // Struct:
    //     TGfxDeviceInfo
    //
    // Description:
    //     A structure with basic device information.
    //
    //////////////////////////////////////////////////////////////////////////////
    typedef struct SGfxDeviceInfo
    {
        GTDI_PLATFORM_INDEX PlatformIndex;
        TGfxGtType          GtType;
        uint32_t            ThreadsPerEu;
        uint32_t            PlatformVersion;
    } TGfxDeviceInfo;

    //////////////////////////////////////////////////////////////////////////////
    //
    // Class:
    //     CSemaphore
    //
    // Description:
    //     Used in driver interface to provide semaphore functionality on different
    //     OSes.
    //
    //////////////////////////////////////////////////////////////////////////////
    class CSemaphore
    {
    public:
        CSemaphore();
        bool     Notify();
        void     Wait();
        bool     WaitFor( const uint64_t timeoutMs );
        bool     TryWait();
        uint32_t GetValue();

    private:
        std::mutex              m_mutex;
        std::condition_variable m_conditionVariable;
        uint32_t                m_count;
    };

    //////////////////////////////////////////////////////////////////////////////
    //
    // Class:
    //     CAdapterHandleLinux
    //
    // Description:
    //     Adapter handle wrapper class for Linux. Keeps DRM file descriptor.
    //
    //////////////////////////////////////////////////////////////////////////////
    class CAdapterHandleLinux : public CAdapterHandle
    {
    public:
        CAdapterHandleLinux( int32_t adapterHandle );
        virtual ~CAdapterHandleLinux();

        virtual TCompletionCode Close( const uint32_t adapterId ) final;
        virtual bool            IsValid() const final;

        operator int() const;

    private:
        static constexpr int32_t InvalidValue = -1;

        int32_t m_handle;
    };

    //////////////////////////////////////////////////////////////////////////////
    //
    // Class:
    //     CDriverInterfaceLinuxCommon
    //
    // Description:
    //     Common driver interface class implementation for Linux based systems.
    //
    //////////////////////////////////////////////////////////////////////////////
    class CDriverInterfaceLinuxCommon : public CDriverInterface
    {
    public: // Constructor & Destructor
        CDriverInterfaceLinuxCommon( CAdapterHandle& adapterHandle, const TDrmVersion version );
        virtual ~CDriverInterfaceLinuxCommon();

        CDriverInterfaceLinuxCommon( const CDriverInterfaceLinuxCommon& )            = delete; // Delete copy-constructor
        CDriverInterfaceLinuxCommon& operator=( const CDriverInterfaceLinuxCommon& ) = delete; // Delete assignment operator

    public: // Methods
        // Static
        static TCompletionCode GetGfxDeviceInfo( int32_t deviceId, TGfxDeviceInfo& gfxDeviceInfo );
        static TAdapterType    GetAdapterType( const TGfxDeviceInfo& gfxDeviceInfo );
        static TDrmVersion     GetDrmVersion( int32_t drmFd );

        // Read global symbols per tile.
        virtual TCompletionCode GetEuCoresTotalCount( GTDIDeviceInfoParamExtOut& out, CMetricsDevice& metricsDevice )       = 0;
        virtual TCompletionCode GetEuCoresPerSubsliceCount( GTDIDeviceInfoParamExtOut& out, CMetricsDevice& metricsDevice ) = 0;
        virtual TCompletionCode GetSubsliceMask( int64_t& subsliceMask, CMetricsDevice& metricsDevice )                     = 0;
        virtual TCompletionCode GetSliceMask( int32_t& sliceMask, CMetricsDevice& metricsDevice ) final;

        // General
        virtual TCompletionCode ForceSupportDisable() final;
        virtual TCompletionCode SendSupportEnableEscape( bool enable ) final;
        virtual TCompletionCode SendDeviceInfoParamEscape( GTDI_DEVICE_PARAM param, GTDIDeviceInfoParamExtOut& out, CMetricsDevice& metricsDevice ) final;
        virtual TCompletionCode GetMaxMinOaBufferSize( const GTDI_OA_BUFFER_TYPE oaBufferType, const GTDI_DEVICE_PARAM param, uint32_t& value, CMetricsDevice& metricsDevice ) final;
        virtual TCompletionCode SendPmRegsConfig( std::vector<TRegister*>& pmRegs, CMetricSet& metricSet ) final;
        virtual TCompletionCode SendReadRegsConfig( TRegister** regVector, uint32_t regCount ) final;
        virtual TCompletionCode GetPmRegsConfigHandles( uint32_t* oaConfigHandle, uint32_t* rrConfigHandle ) final;
        virtual TCompletionCode ValidatePmRegsConfig( TRegister* regVector, uint32_t regCount, uint32_t platformId ) final;
        virtual TCompletionCode GetGpuCpuTimestamps( CMetricsDevice& device, uint64_t& gpuTimestamp, uint64_t& cpuTimestamp, uint32_t& cpuId, uint64_t& correlationIndicator ) = 0;
        virtual bool            IsTbsEngineValid( const TEngineParamsLatest& engineParams, const uint32_t requestedInstance = -1, const bool isOam = false ) const             = 0;
        TCompletionCode         GetOaTimestamp( const uint64_t csTimestamp, uint64_t& oaTimestamp );

        // OA stream
        virtual TCompletionCode OpenIoStream( COAConcurrentGroup& oaConcurrentGroup, const uint32_t processId, uint32_t& nsTimerPeriod, uint32_t& bufferSize ) final;
        virtual TCompletionCode ReadIoStream( COAConcurrentGroup& oaConcurrentGroup, char* reportData, uint32_t& reportsCount, uint32_t& frequency, GTDIReadCounterStreamExceptions& exceptions ) final;
        virtual TCompletionCode CloseIoStream( COAConcurrentGroup& oaConcurrentGroup ) final;
        virtual TCompletionCode ChangeIoStreamState( COAConcurrentGroup& oaConcurrentGroup, TIoStreamState state, uint32_t& nsTimerPeriod ) final;
        virtual TCompletionCode HandleIoStreamExceptions( COAConcurrentGroup& oaConcurrentGroup, const uint32_t processId, uint32_t& reportCount, const GTDIReadCounterStreamExceptions exceptions ) final;
        virtual TCompletionCode WaitForIoStreamReports( COAConcurrentGroup& oaConcurrentGroup, const uint32_t milliseconds ) final;
        virtual bool            IsIoMeasurementInfoAvailable( const TIoMeasurementInfoType ioMeasurementInfoType ) final;
        virtual bool            IsStreamTypeSupported( const TStreamType streamType ) final;

        // EUSS stream
        virtual TCompletionCode OpenEussStream( CEUSSConcurrentGroup& eussConcurrentGroup, const uint32_t sampleRate, const uint32_t eussBufferSize, TIoStreamState& defaultState )                               = 0;
        virtual TCompletionCode ReadEussStream( CEUSSConcurrentGroup& eussConcurrentGroup, const uint32_t reportSize, const uint32_t reportsToRead, char* reportData, uint32_t& readBytes, bool& bufferOverflow ) = 0;
        virtual TCompletionCode CloseEussStream( CEUSSConcurrentGroup& eussConcurrentGroup )                                                                                                                      = 0;
        virtual TCompletionCode ChangeEussStreamState( CEUSSConcurrentGroup& eussConcurrentGroup, TIoStreamState state, uint32_t& sampleRate )                                                                    = 0;
        virtual TCompletionCode WaitForEussStreamReports( CEUSSConcurrentGroup& eussConcurrentGroup, const uint32_t milliseconds, const uint32_t reportSize )                                                     = 0;

        // Overrides
        virtual TCompletionCode SetFrequencyOverride( CMetricsDevice& device, const TSetFrequencyOverrideParams_1_2& params ) final;
        virtual bool            IsOverrideAvailable( TOverrideType overrideType ) final;
        virtual bool            IsSubDeviceSupported()                         = 0;
        virtual TCompletionCode EnumerateSubDevices( CSubDevices& subDevices ) = 0;
        virtual TQueryMode      GetQueryModeOverride() final;

    protected:
        virtual bool CreateContext() = 0;
        virtual void DeleteContext() final;

    protected:
        // OA
        virtual TCompletionCode OpenOaStream( COAConcurrentGroup& oaConcurrentGroup, const uint32_t oaMetricSetId, const uint32_t timerPeriodExponent, uint32_t bufferSize )                                                       = 0;
        virtual TCompletionCode ReadOaStream( COAConcurrentGroup& oaConcurrentGroup, const uint32_t reportSize, const uint32_t reportsToRead, char* reportData, uint32_t& readBytes, GTDIReadCounterStreamExceptions& exceptions ) = 0;
        TCompletionCode         CloseOaStream( COAConcurrentGroup& oaConcurrentGroup );
        TCompletionCode         WaitForOaStreamReports( COAConcurrentGroup& oaConcurrentGroup, uint32_t timeoutMs );
        virtual TCompletionCode ChangeIoStreamState( const int32_t streamId, const TIoStreamState state ) = 0;
        std::string             GenerateConfigGuid( const uint32_t subDeviceIndex, const TReportType reportType, const uint64_t hash, const TConfigurationType configType );
        virtual TCompletionCode AddOaConfig( TRegister** regVector, const uint32_t regCount, const uint32_t subDeviceIndex, const TReportType reportType, const TConfigurationType configType, int32_t& addedConfigId ) = 0;
        virtual TCompletionCode RemoveOaConfig( const int32_t oaConfigId ) final;
        void                    RemoveAllAddedOaConfigs();
        TCompletionCode         GetOaMetricSetId( const char* guid, int32_t& oaMetricSetId );
        TCompletionCode         ValidateAddOaConfigParams( TRegister** regVector, const uint32_t regCount, const TConfigurationType configType, int32_t& addedConfigId );
        TCompletionCode         GetAddedOaConfigId( const std::string& guid, int32_t& addedConfigId );
        virtual bool            IsOaMertConfigSupported()                       = 0;
        virtual int32_t         RemoveOaConfig( const uint64_t oaConfigId )     = 0;
        virtual uint32_t        GetOaReportType( const TReportType reportType ) = 0;
        virtual TCompletionCode GetOaTimestampFrequency( uint64_t& frequency )  = 0;
        virtual TCompletionCode GetCsTimestampFrequency( uint64_t& frequency )  = 0;

        // DRM
        bool            InitializeIntelDrm();
        void            DeinitializeIntelDrm();
        int32_t         GetDrmCardNumber( int32_t drmFd );
        TCompletionCode AcquireAdapterId();

        // SysFs
        virtual void    GetSysFsPath( CMetricsDevice& device, const TSysFsType fileType, char* filePath, const uint32_t filePathLength ) = 0;
        TCompletionCode ReadSysFsFile( CMetricsDevice& device, const TSysFsType fileType, uint64_t* readValue );
        TCompletionCode WriteSysFsFile( CMetricsDevice& device, const TSysFsType fileType, uint64_t value );
        TCompletionCode ReadUInt64FromFile( const char* filePath, uint64_t* readValue );
        TCompletionCode WriteUInt64ToFile( const char* filePath, uint64_t value );

        // IOCTL
        static int32_t SendIoctl( int32_t drmFd, uint32_t request, void* argument );

        // Device info params
        TCompletionCode         GetGfxDeviceInfo( const TGfxDeviceInfo*& gfxDeviceInfo );
        virtual TCompletionCode GetDeviceId( int32_t& deviceId )    = 0;
        virtual TCompletionCode GetRevisionId( int32_t& evisionId ) = 0;
        TCompletionCode         GetGpuFrequencyInfo( CMetricsDevice& device, uint64_t* minFrequency, uint64_t* maxFrequency, uint64_t* actFrequency, uint64_t* boostFrequency );
        TCompletionCode         GetGpuTimestampFrequency( uint64_t& gpuTimestampFrequency );
        TCompletionCode         GetGpuTimestampPeriodNs( uint64_t& gpuTimestampPeriodNs );

        virtual TCompletionCode GetOaBufferSize( const int32_t streamId, uint32_t& oaBufferSize )                            = 0;
        virtual TCompletionCode GetOaBufferSupportedSizes( const uint32_t platformId, uint32_t& minSize, uint32_t& maxSize ) = 0;
        virtual uint32_t        GetOaBufferCount( CMetricsDevice& metricsDevice )                                            = 0;
        virtual uint32_t        GetOaBufferMask( CMetricsDevice& metricsDevice )                                             = 0;
        virtual TCompletionCode GetL3NodeTotalCount( CMetricsDevice& metricsDevice, uint32_t& l3NodeCount )                  = 0;
        virtual TCompletionCode GetL3BankTotalCount( CMetricsDevice& metricsDevice, uint32_t& l3BankCount )                  = 0;
        virtual TCompletionCode GetCopyEngineTotalCount( CMetricsDevice& metricsDevice, uint32_t& copyEngineCount )          = 0;
        virtual TCompletionCode GetComputeEngineTotalCount( CMetricsDevice& metricsDevice, uint32_t& computeEngineCount )    = 0;
        virtual TCompletionCode GetSqidiTotalCount( CMetricsDevice& metricsDevice, uint32_t& sqidiCount )                    = 0;
        virtual TCompletionCode GetL3BankMask( CMetricsDevice& metricsDevice, uint64_t& l3BankMask )                         = 0;
        virtual TCompletionCode GetL3NodeMask( CMetricsDevice& metricsDevice, uint64_t& l3NodeMask )                         = 0;
        virtual TCompletionCode GetCopyEngineMask( CMetricsDevice& metricsDevice, uint64_t& copyEngineMask )                 = 0;

        // Device info utils
        uint32_t   GetGtMaxSlice();
        uint32_t   GetGtMaxSubslicePerSlice();
        uint32_t   GetGtMaxDualSubslicePerSlice();
        uint32_t   GetGtMaxL3Node();
        uint32_t   GetGtMaxL3BankPerL3Node();
        uint32_t   GetGtMaxCopyEngine();
        uint32_t   GetGtMaxSqidi();
        bool       IsDualSubsliceSupported();
        TGfxGtType MapDeviceInfoToInstrGtTypeGfxVer12( const TGfxDeviceInfo& gfxDeviceInfo, CMetricsDevice& metricsDevice );

        // General utils
        uint32_t        GetTimerPeriodExponent( uint32_t nsTimerPeriod );
        uint32_t        GetNsTimerPeriod( uint32_t timerPeriodExponent );
        uint32_t        CalculateOaBufferSize( const uint32_t requestedBufferSize, CMetricsDevice& metricsDevice );
        TCompletionCode GetOamBaseEngineInstance( CSubDevices& subDevices, const uint32_t subDeviceIndex, const uint32_t videoEnhanceEngineClass, uint32_t& baseEngineInstance );

    protected:
        // Variables
        CAdapterHandleLinux& m_DrmDeviceHandle; // Adapter handle with which this driver interface communicates.
                                                // Important: handle owned by CAdapter object.
        int32_t     m_DrmCardNumber;            // Used for SysFs reads / writes
        TDrmVersion m_DrmVersion;

        // Query
        std::shared_mutex m_Mutex;
        std::set<int32_t> m_AddedOaConfigs; // IDs of configurations added to kmd for the need of query, needed for later config removal

        // Cached values
        uint64_t       m_CachedBoostFrequency;
        uint64_t       m_CachedMinFrequency;
        uint64_t       m_CachedMaxFrequency;
        TGfxDeviceInfo m_CachedGfxDeviceInfo;
        int32_t        m_CachedDeviceId;
        int32_t        m_CachedRevisionId;
        uint64_t       m_CachedOaTimestampFrequency;
        uint64_t       m_CachedCsTimestampFrequency;
    };

} // namespace MetricsDiscoveryInternal
