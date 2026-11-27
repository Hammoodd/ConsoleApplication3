#include <filesystem>
#include <iostream>
#include <memory>
#include "Database.h"
#include "MessageState.h"
#include "PriorityStrategy.h"
#include "MessageObserver.h"
#include "MessageCommand.h"

int main() {
    try {
        const std::string dbFile = "messaging_p10.db";
        std::filesystem::remove(dbFile);

        auto storage = createStorage(dbFile);
        storage.sync_schema();

        int userId = storage.insert(User{ 0, "artem", "artem@mail.com", "online" });
        std::string text = "Draft message";

        EditMessageTextCommand editCmd(text, "Final message");
        editCmd.execute();

        int msgId = storage.insert(Message{ 0, userId, "2026-11-27 21:30", text, static_cast<int>(text.size()) });

        MessageEventBus bus;
        auto counter = std::make_shared<MessageCounterObserver>();
        auto journal = std::make_shared<MessageJournalObserver>();
        bus.subscribe(counter);
        bus.subscribe(journal);
        bus.notify({ MessageEventType::Created, msgId, "Created" });

        MessageContext msgCtx(storage, msgId, "Created", std::make_unique<CreatedState>());
        msgCtx.send();
        bus.notify({ MessageEventType::DeliveryStatusChanged, msgId, "Sent" });
        msgCtx.deliver();
        bus.notify({ MessageEventType::DeliveryStatusChanged, msgId, "Delivered" });

        PriorityCalculator calc(std::make_unique<MaxPriorityStrategy>());
        PriorityParams params{ 8.0, 9.0, 120.0 };
        std::cout << "Max: " << calc.calculate(params) << '\n';

        calc.setStrategy(std::make_unique<WeightedPriorityStrategy>());
        std::cout << "Weighted: " << calc.calculate(params) << '\n';

        calc.setStrategy(std::make_unique<NormalizedWeightedPriorityStrategy>());
        std::cout << "Normalized: " << calc.calculate(params) << '\n';

        bus.unsubscribe(journal);
        std::cout << "Created count: " << counter->count()
            << ", History rows: " << storage.count<MessageStatusHistory>() << '\n';
    }
    catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
