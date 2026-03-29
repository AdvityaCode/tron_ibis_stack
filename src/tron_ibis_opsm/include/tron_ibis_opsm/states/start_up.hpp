#pragma once
#include <crest_state_machine/StateManager.hpp>
#include <tron_ibis_opsm/types.hpp>

namespace tron_ibis_opsm {

using IbisStateBase = crest::State<RobotState, IbisContext, IbisOutput, IbisStatus>;

class StartUpState : public IbisStateBase {
public:
  StartUpState();

  void onEntry(IbisContext& ctx) override;
  void onExit(IbisContext& ctx) override;
  IbisStatus execute(IbisContext& ctx, IbisOutput& output) override;
  RobotState checkTransition(const IbisContext& ctx) const override;
  const char* name() const override;

private:
  mutable int startup_ticks_{0};  // counts ticks for auto-transition to SIT
};

} // namespace tron_ibis_opsm