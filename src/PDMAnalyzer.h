#ifndef PDM_ANALYZER_H
#define PDM_ANALYZER_H

#include <Analyzer.h>
#include "PDMAnalyzerSettings.h"
#include "PDMAnalyzerResults.h"
#include "PDMSimulationDataGenerator.h"
#include <memory>

class ANALYZER_EXPORT PDMAnalyzer : public Analyzer2
{
  public:
    PDMAnalyzer();
    virtual ~PDMAnalyzer();

    virtual void SetupResults();
    virtual void WorkerThread();

    virtual U32 GenerateSimulationData( U64 newest_sample_requested, U32 sample_rate, SimulationChannelDescriptor** simulation_channels );
    virtual U32 GetMinimumSampleRateHz();

    virtual const char* GetAnalyzerName() const;
    virtual bool NeedsRerun();

  protected: // vars
    PDMAnalyzerSettings mSettings;
    std::unique_ptr<PDMAnalyzerResults> mResults;
    AnalyzerChannelData* mClock;
    AnalyzerChannelData* mData;

    PDMSimulationDataGenerator mSimulationDataGenerator;
    bool mSimulationInitilized;
};

extern "C" ANALYZER_EXPORT const char* __cdecl GetAnalyzerName();
extern "C" ANALYZER_EXPORT Analyzer* __cdecl CreateAnalyzer();
extern "C" ANALYZER_EXPORT void __cdecl DestroyAnalyzer( Analyzer* analyzer );

#endif // PDM_ANALYZER_H
