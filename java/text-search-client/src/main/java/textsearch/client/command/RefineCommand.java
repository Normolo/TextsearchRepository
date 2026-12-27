package textsearch.client.command;

import textsearch.client.error.InvalidInputException;
import textsearch.client.history.SearchHistory;
import textsearch.client.model.SearchForm;

/** Repeats the latest search with extra keywords or options. */
public final class RefineCommand extends SearchCommand {

    private RefineCommand(SearchForm changes) {
        super(changes);
    }

    /** latest() hands out a deep copy, so the earlier search stays as it was. */
    @Override
    protected SearchForm prepare(SearchForm changes, SearchHistory history) {
        SearchForm refined = history.latest().orElseThrow(
                () -> new InvalidInputException("there is no earlier search to refine"));
        refined.mergeFrom(changes);
        return refined;
    }

    public static final class Factory extends FormFactory {
        public Factory() {
            super("refine", "refine [KEYWORD...] [--max N] [--segments]",
                    "repeat the latest search with more keywords or options");
        }

        @Override
        protected Command createCommand(Arguments arguments) {
            if (arguments.values().isEmpty() && arguments.options().isEmpty() && arguments.flags().isEmpty()) {
                throw new InvalidInputException("nothing to change: give a keyword, --max or --segments");
            }
            return new RefineCommand(formFrom(arguments));
        }
    }
}
