import java.io.*;
import java.net.*;

/**
 * @class RemoteClient
 * @brief Gère la communication réseau avec le serveur C++.
 *
 * Cette classe ouvre une connexion socket,
 * envoie une commande au serveur et récupère
 * la réponse sous forme de chaîne de caractères.
 */
public class RemoteClient {

    private String host;
    private int port;

    /**
    * Constructeur du client réseau.
    *
    * @param host adresse du serveur
    * @param port numéro du port utilisé
    */
    public RemoteClient(String host, int port) {
        this.host = host;
        this.port = port;
    }

    /**
    * Envoie une commande au serveur et retourne la réponse.
    *
    * @param command commande à envoyer (ex: "print photo1")
    * @return réponse renvoyée par le serveur
    */
    public String sendCommand(String command) {

        try (
            Socket socket = new Socket(host, port);
            PrintWriter out = new PrintWriter(socket.getOutputStream(), true);
            BufferedReader in = new BufferedReader(
                    new InputStreamReader(socket.getInputStream()))
        ) {
            out.println(command);

            String response = in.readLine();
            return response;

        } catch (IOException e) {
            return "Erreur de connexion au serveur";
        }
    }
}
