package textsearch.client.command;

import textsearch.client.history.SearchHistory;
import textsearch.client.model.SearchForm;

import java.util.Set;

/** Searches for the documents that contain every keyword. */
public class SearchCommand extends Command {
    private final SearchForm form;

    protected SearchCommand(SearchForm form) {
        this.form = form;
    }

    /** Only a search that the service answered is added to the history. */
    @Override
    public final void execute(CommandContext context) {
        SearchHistory history = context.loadHistory();
        SearchForm prepared = prepare(form, history);
        context.printer().results(context.gateway().search(prepared.toQuery()));
        history.add(prepared);
        context.saveHistory(history);
    }

    /** The form to send. A plain search sends what the user typed. */
    protected SearchForm prepare(SearchForm typed, SearchHistory history) {
        return typed;
    }

    /** Shared by the commands that describe a search on the command line. */
    protected abstract static class FormFactory extends CommandFactory {
        private static final String MAX = "--max";
        private static final String SEGMENTS = "--segments";

        protected FormFactory(String name, String usage, String description) {
            super(name, usage, description);
        }

        @Override
        protected final Set<String> options() {
            return Set.of(MAX);
        }

        @Override
        protected final Set<String> flags() {
            return Set.of(SEGMENTS);
        }

        protected static SearchForm formFrom(Arguments arguments) {
            SearchForm form = new SearchForm(arguments.values());
            arguments.positiveOption(MAX).ifPresent(form::limitTo);
            if (arguments.flags().contains(SEGMENTS)) {
                form.includeSegments();
            }
            return form;
        }
    }

    public static final class Factory extends FormFactory {
        public Factory() {
            super("search", "search KEYWORD... [--max N] [--segments]",
                    "find documents containing every keyword, best match first");
        }

        @Override
        protected Command createCommand(Arguments arguments) {
            SearchForm form = formFrom(arguments);
            form.toQuery(); // reports a missing keyword before anything is sent
            return new SearchCommand(form);
        }
    }
}
