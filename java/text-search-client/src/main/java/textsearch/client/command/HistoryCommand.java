package textsearch.client.command;

import textsearch.client.error.InvalidInputException;

/** Lists the recent searches, oldest first. */
public final class HistoryCommand extends Command {

    private HistoryCommand() {}

    @Override
    public void execute(CommandContext context) {
        context.printer().history(context.loadHistory().queries());
    }

    public static final class Factory extends CommandFactory {
        public Factory() {
            super("history", "history", "list the recent searches");
        }

        @Override
        protected Command createCommand(Arguments arguments) {
            if (!arguments.values().isEmpty()) {
                throw new InvalidInputException("history takes no arguments");
            }
            return new HistoryCommand();
        }
    }
}
