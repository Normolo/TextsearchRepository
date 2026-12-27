package textsearch.client;

import textsearch.client.command.CommandFactory;
import textsearch.client.command.DeleteCommand;
import textsearch.client.command.GetCommand;
import textsearch.client.command.HistoryCommand;
import textsearch.client.command.RefineCommand;
import textsearch.client.command.SearchCommand;
import textsearch.client.command.UploadCommand;
import textsearch.client.service.GrpcTextSearchFacade;

import java.nio.file.Path;
import java.util.List;

/** Entry point: chooses the concrete classes and starts the application. */
public final class Main {
    private Main() {}

    public static void main(String[] args) {
        List<CommandFactory> factories = List.of(
                new UploadCommand.Factory(),
                new SearchCommand.Factory(),
                new RefineCommand.Factory(),
                new HistoryCommand.Factory(),
                new GetCommand.Factory(),
                new DeleteCommand.Factory());
        Path defaultConfig = Path.of(System.getProperty("textsearch.config", "config/client.properties"));
        TextSearchApp app = new TextSearchApp(
                factories, GrpcTextSearchFacade::new, defaultConfig, System.out, System.err);
        System.exit(app.run(List.of(args)));
    }
}
