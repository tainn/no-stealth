#include "Harness.hpp"

#include <bzfsAPI.h>
#include <string>
#include <vector>

namespace {
  using harness::Bot;
  using harness::Message;
  using harness::Steps;
  using harness::Test;

  std::vector<Message> rejection(const Bot &bot, const std::string &flag) {
    return {{.from = BZ_SERVER, .to = bot.id(), .team = eNoTeam, .text = "No " + flag + " in a duel!"}};
  }

  Steps dropsStealthInDuel(Test *test) {
    const Bot holder{"holder", eRogueTeam};
    const Bot opponent{"opponent", eRogueTeam};
    test->expect(bz_givePlayerFlag(holder.id(), "ST", true));
    co_yield {};

    test->expect(holder.flag().empty());
    test->expect(test->takeMessages() == rejection(holder, "ST"));
  }

  Steps allowsStealthInLargerGames(Test *test) {
    const Bot holder{"holder", eRogueTeam};
    const Bot second{"second", eRogueTeam};
    const Bot third{"third", eRogueTeam};
    test->expect(bz_givePlayerFlag(holder.id(), "ST", true));
    co_yield {};

    test->expect(holder.flag() == "ST");
    test->expect(test->takeMessages().empty());
  }

  Steps ignoresObservers(Test *test) {
    const Bot holder{"holder", eRogueTeam};
    const Bot opponent{"opponent", eRogueTeam};
    const Bot observer{"observer", eObservers};
    test->expect(bz_getTeamCount(eObservers) == 1);
    test->expect(bz_givePlayerFlag(holder.id(), "ST", true));
    co_yield {};

    test->expect(holder.flag().empty());
    test->expect(test->takeMessages() == rejection(holder, "ST"));
  }

  Steps allowsOtherFlags(Test *test) {
    const Bot holder{"holder", eRogueTeam};
    test->expect(bz_givePlayerFlag(holder.id(), "WG", true));
    co_yield {};

    test->expect(holder.flag() == "WG");
    test->expect(test->takeMessages().empty());
  }

  Steps dropsConfiguredFlags(Test *test) {
    const Bot wings{"wings", eRogueTeam};
    const Bot stealth{"stealth", eRogueTeam};
    test->expect(bz_givePlayerFlag(wings.id(), "WG", true));
    test->expect(bz_givePlayerFlag(stealth.id(), "ST", true));
    co_yield {};

    test->expect(wings.flag().empty());
    test->expect(stealth.flag() == "ST");
    test->expect(test->takeMessages() == rejection(wings, "WG"));
  }

  Steps namesRandomFlags(Test *test) {
    const Bot holder{"holder", eRogueTeam};
    test->expect(bz_givePlayerFlag(holder.id(), "ST", true));
    co_yield {};

    test->expect(holder.flag().empty());
    test->expect(test->takeMessages() == rejection(holder, "ST"));
  }

  class NoStealthTest final : public Test {
  public:
    NoStealthTest()
        : Test{{
              {"drops-stealth-in-duel", dropsStealthInDuel},
              {"drops-stealth-with-blank-config", dropsStealthInDuel},
              {"allows-stealth-in-larger-games", allowsStealthInLargerGames},
              {"ignores-observers", ignoresObservers},
              {"allows-other-flags", allowsOtherFlags},
              {"drops-configured-flags", dropsConfiguredFlags},
              {"names-random-flags", namesRandomFlags},
              {"ignores-other-events", harness::ignoresOtherEvents},
          }} {
    }
  };
}

BZ_PLUGIN(NoStealthTest)
