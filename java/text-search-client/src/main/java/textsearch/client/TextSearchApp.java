package textsearch.client;

import textsearch.client.command.Command;
import textsearch.client.command.CommandContext;
import textsearch.client.command.CommandFactory;
import textsearch.client.config.ClientConfig;
import textsearch.client.error.ClientException;
import textsearch.client.error.InvalidInputException;
import textsearch.client.history.BinaryHistoryStore;
import textsearch.client.output.ResultPrinter;
import textsearch.client.service.TextSearchGateway;

import java.io.PrintStream;
import java.nio.file.Path;
import java.util.Collection;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.function.Function;

/**
 * The command-line application: picks the factory for the command that was
 * typed, runs the command, and turns any failure into a message and an exit
 * code. How to reach the service is passed in, not chosen here.
 */
public final class TextSearchApp {
    private static final int OK = 0;

    private final Map<String, CommandFactory> factories = new LinkedHashMap<>(); // keeps help order
    private final Function<ClientConfig, TextSearchGateway> connector;
    private final Path defaultConfig;
    private final PrintStream out;
    private final PrintStream err;

    public TextSearchApp(Collection<CommandFactory> factories,
                         Function<ClientConfig, TextSearchGateway> connector,
                         Path defaultConfig, PrintStream out, PrintStream err) {
        factories.forEach(factory -> this.factories.put(factory.name(), factory));
        this.connector = connector;
        this.defaultConfig = defaultConfig;
        this.out = out;
        this.err = err;
    }

    /** Runs one command line and returns the exit code. */
    public int run(List<String> args) {
        try {
            Path configFile = defaultConfig;
            List<String> words = args;
            if (!words.isEmpty() && words.getFirst().equals("--config")) {
                if (words.size() < 2) {
                    throw new InvalidInputException("option --config needs a file");
                }
                configFile = Path.of(words.get(1));
                words = words.subList(2, words.size());
            }
            if (words.isEmpty()) {
                throw new InvalidInputException("no command given; try 'help'");
            }
            if (words.getFirst().equals("help") || words.getFirst().equals("--help")) {
                printHelp();
                return OK;
            }
            execute(createCommand(words), ClientConfig.load(configFile));
            return OK;
        } catch (ClientException e) {
            err.println("error: " + e.getMessage());
            return e.exitCode();
        }
    }

    private Command createCommand(List<String> words) {
        CommandFactory factory = factories.get(words.getFirst());
        if (factory == null) {
            throw new InvalidInputException("unknown command '" + words.getFirst() + "'; try 'help'");
        }
        return factory.create(words.subList(1, words.size()));
    }

    private void execute(Command command, ClientConfig config) {
        try (TextSearchGateway gateway = connector.apply(config)) {
            command.execute(new CommandContext(gateway,
                    new BinaryHistoryStore(config.historyFile()), new ResultPrinter(out, err)));
        }
    }

    private void printHelp() {
        out.println("usage: textsearch [--config FILE] COMMAND");
        out.println();
        factories.values().forEach(factory ->
                out.printf("  %-44s %s%n", factory.usage(), factory.description()));
        out.printf("  %-44s %s%n", "help", "show this text");
        out.println();
        out.println("exit codes: 0 done, 1 service failure, 2 invalid input, 3 configuration error,");
        out.println("            4 document not found, 5 request rejected, 6 service unavailable");
    }
}
