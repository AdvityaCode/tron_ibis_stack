#pragma once
#include <crest_state_machine/StateManager.hpp>
#include <tron_ibis_opsm/types.hpp>

namespace tron_ibis_opsm {

using IbisStateBase = crest::State<RobotState, IbisContext, IbisOutput, IbisStatus>;

class CleanShutdownState : public IbisStateBase {
public:
  CleanShutdownState();
  
  void onEntry(IbisContext& ctx) override;
  void onExit(IbisContext& ctx) override;
  IbisStatus execute(IbisContext& ctx, IbisOutput& output) override;
  RobotState checkTransition(const IbisContext& ctx) const override;
  const char* name() const override;
};

} // namespace tron_ibis_opsm