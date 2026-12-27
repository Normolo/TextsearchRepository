package textsearch.client.command;

import java.util.List;
import java.util.Set;

/**
 * Creator in the Factory Method pattern. {@link #create} is the same for
 * every command: it splits the words into arguments and hands them to
 * {@link #createCommand}, where each subclass decides which command to
 * build and what arguments it accepts.
 */
public abstract class CommandFactory {
    private final String name;
    private final String usage;
    private final String description;

    protected CommandFactory(String name, String usage, String description) {
        this.name = name;
        this.usage = usage;
        this.description = description;
    }

    public final Command create(List<String> words) {
        return createCommand(Arguments.parse(words, options(), flags()));
    }

    /** The factory method. Throws InvalidInputException for unusable arguments. */
    protected abstract Command createCommand(Arguments arguments);

    /** Options that take a value. */
    protected Set<String> options() {
        return Set.of();
    }

    /** Options that stand alone. */
    protected Set<String> flags() {
        return Set.of();
    }

    public final String name() {
        return name;
    }

    public final String usage() {
        return usage;
    }

    public final String description() {
        return description;
    }
}
