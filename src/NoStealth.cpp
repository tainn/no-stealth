#include <algorithm>
#include <bzfsAPI.h>
#include <cstddef>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace {
  constexpr int DUEL_PLAYERS = 2;

  class NoStealth final : public bz_Plugin {
  public:
    const char *Name() override;

    void Init(const char *config) override;

    void Cleanup() override;

    void Event(bz_EventData *eventData) override;

  private:
    std::vector<std::string> bannedFlags;
  };

  std::string_view trim(const std::string_view text) {
    const std::size_t start = std::min(text.find_first_not_of(' '), text.size());
    return text.substr(start, text.find_last_not_of(' ') + 1 - start);
  }

  bool isDuel() {
    return bz_getPlayerCount() - bz_getTeamCount(eObservers) <= DUEL_PLAYERS;
  }
}

BZ_PLUGIN(NoStealth)

const char *NoStealth::Name() {
  return PLUGIN_NAME;
}

void NoStealth::Init(const char *config) {
  for (const auto part : std::string_view{config} | std::views::split(':')) {
    if (const std::string_view flag = trim(std::string_view{part}); !flag.empty()) {
      bannedFlags.emplace_back(flag);
    }
  }

  if (bannedFlags.empty()) {
    bannedFlags.emplace_back("ST");
  }

  Register(bz_eFlagGrabbedEvent);
}

void NoStealth::Cleanup() {
  Flush();
}

void NoStealth::Event(bz_EventData *eventData) {
  const auto *grab = dynamic_cast<const bz_FlagGrabbedEventData_V1 *>(eventData);

  if (grab == nullptr || !isDuel()) {
    return;
  }

  const std::string flag = grab->flagType;

  if (!std::ranges::contains(bannedFlags, flag)) {
    return;
  }

  bz_removePlayerFlag(grab->playerID);

  const std::string message = "No " + flag + " in a duel!";
  bz_sendTextMessage(BZ_SERVER, grab->playerID, message.c_str());
}
