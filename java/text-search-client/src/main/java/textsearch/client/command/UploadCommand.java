package textsearch.client.command;

import textsearch.client.error.InvalidInputException;

import java.io.IOException;
import java.nio.charset.CharacterCodingException;
import java.nio.file.Files;
import java.nio.file.NoSuchFileException;
import java.nio.file.Path;
import java.util.List;
import java.util.Optional;
import java.util.Set;

/** Uploads one or more text files. */
public final class UploadCommand extends Command {
    private record TextFile(String title, String text) {}

    private final List<Path> files;
    private final Optional<String> title;

    private UploadCommand(List<Path> files, Optional<String> title) {
        this.files = List.copyOf(files);
        this.title = title;
    }

    /** Reads every file before sending the first, so a bad one uploads nothing. */
    @Override
    public void execute(CommandContext context) {
        List<TextFile> documents = files.stream()
                .map(this::toTextFile)
                .toList();
        for (TextFile document : documents) {
            long id = context.gateway().upload(document.title(), document.text());
            context.printer().uploaded(id, document.title());
        }
    }

    private TextFile toTextFile(Path file) {
        String text = read(file);
        return new TextFile(title.orElseGet(() -> titleFrom(file)), text);
    }

    private static String read(Path file) {
        String text;
        try {
            text = Files.readString(file);
        } catch (NoSuchFileException e) {
            throw new InvalidInputException("file not found: " + file, e);
        } catch (CharacterCodingException e) {
            throw new InvalidInputException("not a UTF-8 text file: " + file, e);
        } catch (IOException e) {
            throw new InvalidInputException("cannot read " + file + ": " + e.getMessage(), e);
        }
        if (text.isBlank()) {
            throw new InvalidInputException("file is empty: " + file);
        }
        return text;
    }

    /** The file name without its extension. */
    private static String titleFrom(Path file) {
        String name = file.getFileName().toString();
        int dot = name.lastIndexOf('.');
        return dot > 0 ? name.substring(0, dot) : name;
    }

    public static final class Factory extends CommandFactory {
        private static final String TITLE = "--title";

        public Factory() {
            super("upload", "upload FILE... [--title TITLE]",
                    "upload text files; the title defaults to the file name");
        }

        @Override
        protected Set<String> options() {
            return Set.of(TITLE);
        }

        @Override
        protected Command createCommand(Arguments arguments) {
            Optional<String> title = arguments.option(TITLE);
            if (arguments.values().isEmpty()) {
                throw new InvalidInputException("no file to upload");
            }
            if (title.isPresent() && arguments.values().size() > 1) {
                throw new InvalidInputException("--title can only be used with a single file");
            }
            if (title.filter(String::isBlank).isPresent()) {
                throw new InvalidInputException("the title may not be blank");
            }
            return new UploadCommand(arguments.values().stream().map(Path::of).toList(), title);
        }
    }
}
