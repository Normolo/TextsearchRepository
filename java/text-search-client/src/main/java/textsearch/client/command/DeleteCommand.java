package textsearch.client.command;

/** Deletes a document by its identifier. */
public final class DeleteCommand extends Command {
    private final long documentId;

    private DeleteCommand(long documentId) {
        this.documentId = documentId;
    }

    @Override
    public void execute(CommandContext context) {
        context.gateway().delete(documentId);
        context.printer().deleted(documentId);
    }

    public static final class Factory extends CommandFactory {
        public Factory() {
            super("delete", "delete ID", "delete a document");
        }

        @Override
        protected Command createCommand(Arguments arguments) {
            return new DeleteCommand(arguments.onlyDocumentId());
        }
    }
}
