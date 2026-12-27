package textsearch.client.command;

/** Shows the full text of a document. */
public final class GetCommand extends Command {
    private final long documentId;

    private GetCommand(long documentId) {
        this.documentId = documentId;
    }

    @Override
    public void execute(CommandContext context) {
        context.printer().document(context.gateway().getDocument(documentId));
    }

    public static final class Factory extends CommandFactory {
        public Factory() {
            super("get", "get ID", "show a document's full text");
        }

        @Override
        protected Command createCommand(Arguments arguments) {
            return new GetCommand(arguments.onlyDocumentId());
        }
    }
}
